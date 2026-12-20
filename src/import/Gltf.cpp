#include "Gltf.h"
#define CGLTF_IMPLEMENTATION
#include "cgltf.h"
#include <QBuffer>
#include <QDir>
#include <QFileInfo>
#include <QImageReader>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUuid>
#include <QUrl>
#include <QtEndian>
#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>

namespace en {
namespace {
void require(bool ok, const QString& message)
{
    if (!ok) throw std::runtime_error(message.toStdString());
}

Uuid fresh() { return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString(); }

struct Source {
    QDir folder;
    QMap<QString,QByteArray>* files;
    qint64 remaining = 128 * 1024 * 1024;

    QByteArray read(const QString& path)
    {
        QFile f(path);
        require(f.open(QIODevice::ReadOnly), "Archivo ausente o ilegible: " + path);
        require(f.size() <= remaining, "Dependencias mayores de 128 MiB");
        auto bytes = f.read(remaining+1);
        require(bytes.size()==f.size() && bytes.size()<=remaining, "Lectura incompleta: " + path);
        remaining -= bytes.size();
        if(files) files->insert(folder.relativeFilePath(path), bytes);
        return bytes;
    }

    QByteArray resolve(const char* uri, QString kind)
    {
        require(uri, kind + " sin URI");
        const QByteArray value(uri);
        if (value.startsWith("data:")) {
            const int comma = value.indexOf(',');
            require(comma>0 && value.left(comma).endsWith(";base64"), kind+" requiere base64");
            auto result = QByteArray::fromBase64Encoding(value.mid(comma+1),QByteArray::AbortOnBase64DecodingErrors);
            require(bool(result), kind + " con base64 inválido");
            return result.decoded;
        }
        const QString relative = QUrl::fromPercentEncoding(value);
        require(!relative.contains(':') && !relative.contains('\\') && !relative.contains(QChar::Null)
                && QDir::isRelativePath(relative) && !relative.split('/').contains(".."),
                kind + " requiere una ruta local dentro de la carpeta del modelo");
        QFileInfo info(folder.filePath(relative));
        require(info.isFile(), kind + " ausente: " + relative);
        require(!folder.relativeFilePath(info.canonicalFilePath()).startsWith("../"),
                kind + " fuera de la carpeta del modelo");
        return read(info.canonicalFilePath());
    }
};

void inspect(const QByteArray& bytes, bool binary, StaticModel& model)
{
    QByteArray json = bytes;
    if (binary) {
        auto word = [&](int i) { return qFromLittleEndian<quint32>(bytes.constData()+i); };
        require(bytes.size()>=20 && word(0)==0x46546c67 && word(4)==2 &&
                word(8)==bytes.size() && word(16)==0x4e4f534a && word(12)<=bytes.size()-20,
                "Cabecera GLB 2.0 inválida");
        json = bytes.mid(20,word(12));
    }
    const auto root = QJsonDocument::fromJson(json).object();
    const auto asset = root["asset"].toObject();
    require(asset["version"]=="2.0" && asset["minVersion"].toString("2.0")=="2.0",
            "JSON inválido o versión distinta de glTF 2.0");
    for (auto key : {"nodes","meshes","materials","images","textures","buffers","bufferViews",
                     "accessors","scenes","samplers","extensionsUsed","extensionsRequired"}) {
        require(!root.contains(key) || (root[key].isArray() && !root[key].toArray().isEmpty()),
                QString("Lista glTF inválida: ")+key);
    }
    for (auto m : root["meshes"].toArray())
        require(!m.toObject()["primitives"].toArray().isEmpty(),"Malla sin primitivas");
    for (auto tex : root["textures"].toArray())
        require(tex.toObject().contains("source"),"Textura sin imagen de origen");
    for (const auto& ext : root["extensionsRequired"].toArray())
        require(ext=="KHR_materials_unlit","Extensión requerida no soportada: "+ext.toString());
    require(!root.contains("animations"), "Animaciones no soportadas");
    require(!root.contains("skins"), "Esqueletos y skinning no soportados");
    for (const auto& m : root["meshes"].toArray()) {
        require(!m.toObject().contains("weights"), "Morph targets no soportados");
        for (const auto& p : m.toObject()["primitives"].toArray())
            require(!p.toObject().contains("targets"), "Morph targets no soportados");
    }
    for (const auto& n : root["nodes"].toArray()) {
        auto node = n.toObject();
        for (auto pair : {std::pair{"matrix",16},std::pair{"rotation",4},
                          std::pair{"translation",3},std::pair{"scale",3}}) {
            if (!node.contains(pair.first)) continue;
            const auto values = node[pair.first].toArray();
            require(values.size()==pair.second,"Transformación de nodo incompleta");
            double length = 0;
            for (auto x : values) {
                require(x.isDouble(),"Transformación de nodo no numérica");
                length += x.toDouble()*x.toDouble();
            }
            if (pair.second==4) require(std::abs(length-1)<.001,"Cuaternión de nodo no unitario");
        }
        require(!node.contains("skin"), "Skinning no soportado");
        require(!node.contains("weights"), "Morph targets no soportados");
        require(!node.contains("matrix") || !(node.contains("translation") ||
                node.contains("rotation") || node.contains("scale")), "Nodo con matrix y TRS");
    }
    for (const auto& ext : root["extensionsUsed"].toArray())
        require(ext=="KHR_materials_unlit","Extensión fuera del perfil estático: "+ext.toString());
    for (const auto& entry : root["materials"].toArray()) {
        const auto material = entry.toObject();
        const auto mode = material["alphaMode"].toString("OPAQUE");
        require(mode=="OPAQUE" || mode=="MASK" || mode=="BLEND","alphaMode desconocido");
        if (material.contains("normalTexture") || material.contains("occlusionTexture") ||
            material.contains("emissiveTexture") || material.contains("emissiveFactor") ||
            material["pbrMetallicRoughness"].toObject().contains("metallicRoughnessTexture"))
            model.warnings.emplace_back("Se omiten los canales adicionales del material. Solo se representa el color base.");
    }
    if (json.contains("\"extras\""))
        model.warnings.emplace_back("extras no verificados. Se asignan identidades locales nuevas.");
    if (root.contains("cameras")) model.warnings.emplace_back("Se omiten las cámaras.");
    require(root["scenes"].toArray().size()<=1, "Se admite una sola escena glTF");
}

void checkRanges(cgltf_data& d)
{
    for (size_t i=0;i<d.buffer_views_count;++i) {
        auto& v = d.buffer_views[i];
        require(v.buffer && v.offset<=v.buffer->size && v.size<=v.buffer->size-v.offset &&
                v.stride<=252 && !v.has_meshopt_compression,"Vista de búfer inválida o comprimida");
    }
    for (size_t i=0;i<d.accessors_count;++i) {
        auto& a = d.accessors[i];
        auto* v = a.buffer_view;
        const auto size = cgltf_calc_size(a.type,a.component_type);
        const auto unit = cgltf_component_size(a.component_type);
        require(!a.is_sparse, "Accesores sparse no soportados");
        require(v && size && unit && a.count && a.stride>=size && a.stride<=252 &&
                a.offset<=v->size && size<=v->size-a.offset &&
                a.count-1 <= (v->size-a.offset-size)/a.stride &&
                (a.offset+v->offset)%unit==0 && a.stride%unit==0, "Accesor fuera de rango o desalineado");
    }
}

Primitive primitive(const cgltf_primitive& p, const cgltf_data& d, size_t& budget)
{
    require(p.type==cgltf_primitive_type_triangles && !p.has_draco_mesh_compression,
            "Solo se admiten triángulos sin compresión");
    require(!p.targets_count,"Morph targets no soportados");
    Primitive out;
    out.material = p.material ? int(p.material-d.materials)+1 : 0;
    auto* pos = cgltf_find_accessor(&p,cgltf_attribute_type_position,0);
    auto* norm = cgltf_find_accessor(&p,cgltf_attribute_type_normal,0);
    auto* uv = cgltf_find_accessor(&p,cgltf_attribute_type_texcoord,0);
    require(pos && pos->type==cgltf_type_vec3 && pos->component_type==cgltf_component_type_r_32f,
            "POSITION ausente o inválido");
    require(!norm || (norm->type==cgltf_type_vec3 && norm->component_type==cgltf_component_type_r_32f),
            "NORMAL inválida");
    require(!uv || (uv->type==cgltf_type_vec2 && (uv->component_type==cgltf_component_type_r_32f ||
            (uv->normalized && (uv->component_type==cgltf_component_type_r_8u ||
                                uv->component_type==cgltf_component_type_r_16u)))), "UV inválidas");
    require(uv || !p.material || !p.material->pbr_metallic_roughness.base_color_texture.texture,
            "Falta TEXCOORD_0 para la textura");
    for (size_t i=0;i<p.attributes_count;++i) {
        auto type = p.attributes[i].type;
        require(type!=cgltf_attribute_type_joints && type!=cgltf_attribute_type_weights,"Skinning no soportado");
        require(type!=cgltf_attribute_type_color,"Color por vértice no soportado");
    }
    const auto count = p.indices ? p.indices->count : pos->count;
    require(count%3==0 && count+pos->count<=budget,"Cantidad de vértices o índices inválida o excesiva");
    budget -= count+pos->count;
    out.vertices.resize(pos->count);
    for (size_t i=0;i<pos->count;++i) {
        auto& v = out.vertices[i];
        auto load = [i](const cgltf_accessor* a, auto& values) {
            if (!a) return;
            require(cgltf_accessor_read_float(a,i,values.data(),values.size()),"Error leyendo atributo");
            for (float x : values) require(std::isfinite(x),"Atributo no finito");
        };
        load(pos,v.position);
        load(norm,v.normal);
        load(uv,v.uv);
    }
    out.indices.reserve(count);
    for (size_t i=0;i<count;++i) {
        const auto index = p.indices ? cgltf_accessor_read_index(p.indices,i) : i;
        require(index<pos->count,"Índice de vértice inválido");
        out.indices.push_back(uint32_t(index));
    }
    return out;
}
}

StaticModel readGltf(const QString& file, const Uuid& catalog, QMap<QString,QByteArray>* files, std::function<Uuid()> next)
{
    Source source{QFileInfo(file).absoluteDir(),files};
    if(!next) next=fresh;
    const auto bytes = source.read(file);
    StaticModel model;
    model.ref = {catalog,next()};
    auto identity = [&] { return PartId{model.ref.resource,next()}; };
    inspect(bytes,file.endsWith(".glb",Qt::CaseInsensitive),model);
    cgltf_options options{};
    cgltf_data* raw = nullptr;
    require(cgltf_parse(&options,bytes.constData(),bytes.size(),&raw)==cgltf_result_success,
            "Estructura glTF inválida o referencias no resueltas");
    std::unique_ptr<cgltf_data,decltype(&cgltf_free)> holder(raw,cgltf_free);
    auto& d = *raw;
    require(!d.animations_count && !d.skins_count,"Animación o skinning fuera del perfil");
    require(d.nodes_count<=50000 && d.images_count<=128,"Demasiados nodos o imágenes");
    checkRanges(d);
    for (size_t i=0;i<d.nodes_count;++i)
        require(!d.nodes[i].has_mesh_gpu_instancing,"Instanciación GPU de glTF no soportada");
    std::vector<QByteArray> buffers(d.buffers_count);
    for (size_t i=0;i<d.buffers_count;++i) {
        auto& b = d.buffers[i];
        if (!b.uri) {
            require(i==0 && d.bin && d.bin_size>=b.size,"Falta el bloque BIN del GLB");
            b.data = const_cast<void*>(d.bin);
        } else {
            buffers[i] = source.resolve(b.uri,"Búfer");
            require(size_t(buffers[i].size())>=b.size,"Búfer truncado");
            b.data = buffers[i].data();
        }
    }
    require(cgltf_validate(&d)==cgltf_result_success,"glTF inválido: revisar índices, jerarquía y referencias");
    qint64 pixels = 32000000;
    for (size_t i=0;i<d.images_count;++i) {
        auto& im = d.images[i];
        auto* v = im.buffer_view;
        require(bool(v)!=bool(im.uri),"Origen de imagen inválido");
        QByteArray encoded = v ? QByteArray(reinterpret_cast<const char*>(cgltf_buffer_view_data(v)),v->size)
                               : source.resolve(im.uri,"Textura");
        QBuffer stream(&encoded);
        stream.open(QIODevice::ReadOnly);
        QImageReader reader(&stream);
        const auto format = reader.format();
        require(format=="png" || format=="jpeg","Textura inválida. Se requiere PNG o JPEG");
        const auto size = reader.size();
        require(size.width()>0 && size.height()>0 && size.width()<=4096 && size.height()<=4096 &&
                (pixels -= qint64(size.width())*size.height())>=0,"Textura inválida o demasiado grande");
        auto image = reader.read().convertToFormat(QImage::Format_RGBA8888);
        require(!image.isNull() && image.size()==size,"Error al decodificar textura");
        model.images.push_back({identity(),image.width(),image.height(),
                                {image.constBits(),image.constBits()+image.sizeInBytes()}});
    }
    model.materials.emplace_back().id = identity();
    for (size_t i=0;i<d.materials_count;++i) {
        const auto& m = d.materials[i];
        Material mat;
        mat.id = identity();
        mat.twoSided = m.double_sided;
        mat.unlit = m.unlit;
        mat.alpha = m.alpha_mode==cgltf_alpha_mode_mask ? Alpha::Mask :
                    m.alpha_mode==cgltf_alpha_mode_blend ? Alpha::Blend : Alpha::Opaque;
        mat.cutoff = m.alpha_cutoff;
        require(mat.cutoff>=0 && std::isfinite(mat.cutoff),"Corte alfa inválido");
        if (m.has_pbr_metallic_roughness) {
            const auto& pbr = m.pbr_metallic_roughness;
            std::copy_n(pbr.base_color_factor,4,mat.color.begin());
            for (float c : mat.color) require(c>=0 && c<=1,"Color base fuera de rango");
            auto& view = pbr.base_color_texture;
            if (auto* tex = view.texture) {
                require(tex->image && view.texcoord==0 && !view.has_transform,
                        "Textura ausente o coordenadas distintas de TEXCOORD_0");
                mat.image = int(tex->image-d.images);
                if (tex->sampler) {
                    auto wrap = [](cgltf_wrap_mode mode) {
                        if (mode==cgltf_wrap_mode_repeat) return Wrap::Repeat;
                        if (mode==cgltf_wrap_mode_clamp_to_edge) return Wrap::Clamp;
                        require(mode==cgltf_wrap_mode_mirrored_repeat,"Modo de repetición UV inválido");
                        return Wrap::Mirror;
                    };
                    mat.wrapS = wrap(tex->sampler->wrap_s);
                    mat.wrapT = wrap(tex->sampler->wrap_t);
                    if (tex->sampler->min_filter || tex->sampler->mag_filter)
                        model.warnings.emplace_back("Se usa el filtrado del visor en lugar del filtro del sampler.");
                }
            }
        }
        model.materials.push_back(mat);
    }
    size_t budget = 4000000;
    for (size_t i=0;i<d.meshes_count;++i) {
        ModelMesh mesh{identity(),{}};
        for (size_t j=0;j<d.meshes[i].primitives_count;++j)
            mesh.primitives.push_back(primitive(d.meshes[i].primitives[j],d,budget));
        model.meshes.push_back(std::move(mesh));
    }
    std::vector<bool> seen(d.nodes_count);
    size_t expanded = 0;
    auto traverse = [&](auto& self,cgltf_node* node,int parent,int depth)->void {
        require(node && depth<256 && !seen[node-d.nodes],"Nodo repetido, ciclo o jerarquía excesiva");
        seen[node-d.nodes] = true;
        ModelNode out;
        out.id=identity();
        out.parent = parent;
        if (node->mesh) {
            out.mesh = int(node->mesh-d.meshes);
            for (auto& part : model.meshes[out.mesh].primitives)
                expanded += part.indices.size();
            require(expanded<=3000000,"Modelo expandido demasiado grande");
        }
        float matrix[16];
        cgltf_node_transform_local(node,matrix);
        for (int i=0;i<16;++i) {
            require(std::isfinite(matrix[i]),"Transformación no finita");
            out.local[4*(i%4)+i/4] = matrix[i];
        }
        const int index = int(model.nodes.size());
        model.nodes.push_back(out);
        for (size_t i=0;i<node->children_count;++i) self(self,node->children[i],index,depth+1);
    };
    if (d.scenes_count) {
        auto& scene = d.scenes[0];
        for (size_t i=0;i<scene.nodes_count;++i) traverse(traverse,scene.nodes[i],-1,0);
    } else {
        for (size_t i=0;i<d.nodes_count;++i)
            if (!d.nodes[i].parent) traverse(traverse,d.nodes+i,-1,0);
    }
    require(expanded>0,"El modelo no contiene triángulos en la escena");
    if (model.nodes.size()!=d.nodes_count) model.warnings.emplace_back("Se omiten nodos fuera de la escena.");
    return model;
}
}

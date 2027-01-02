#include "Geometry.h"
#include "store/InstanceCompatibility.h"
#include "scene/Figures.h"
#include "scene/AppearanceGeometry.h"
#include "scene/SampleScene.h"

#include <cmath>
#include <algorithm>
#include <stdexcept>

namespace en {

Geometry::Geometry()
{
    int first = 0;
    auto finish = [&] {
        const int next = int(data.size());
        const Range range{first, next - first};
        first = next;
        return range;
    };
    auto line = [&](QVector3D a, QVector3D b) {
        data.push_back({a, {}});
        data.push_back({b, {}});
    };
    auto quad = [&](Vertex a, Vertex b, Vertex c, Vertex d) {
        data.insert(data.end(), {a, b, c, a, c, d});
    };

    for (bool major : {false, true}) {
        for (int i = -50; i <= 50; ++i) {
            if ((i % 5 == 0) != major)
                continue;
            const float p = float(i);
            line({p, 0, -50}, {p, 0, 50});
            line({-50, 0, p}, {50, 0, p});
        }
        (major ? majorGrid : grid) = finish();
    }

    const QVector3D unit[] = {{1,0,0}, {0,1,0}, {0,0,1}};
    for (int i = 0; i < 3; ++i) {
        line({}, unit[i] * (i == 1 ? 3 : 8));
        axes[i] = finish();
    }
    for (int i = 0; i < 3; ++i) {
        for (float sign : {-1.f, 1.f}) {
            const QVector3D n = unit[i] * sign;
            const QVector3D u = unit[(i+1) % 3] * 0.5f;
            const QVector3D v = QVector3D::crossProduct(n, u);
            const QVector3D p = n * 0.5f;
            quad({p-u-v, n}, {p+u-v, n}, {p+u+v, n}, {p-u+v, n});
        }
    }
    cube = finish();

    constexpr int slices = 48;
    constexpr float pi = 3.14159265f;
    auto radial = [](int i) {
        const float angle = 2 * pi * i / slices;
        return QVector3D(std::cos(angle), 0, std::sin(angle));
    };
    auto point = [&](int i, int j) {
        const float angle = pi * (float(j) / (slices / 2) - 0.5f);
        const auto n = radial(i) * std::cos(angle) + unit[1] * std::sin(angle);
        return Vertex{n * 0.5f, n};
    };
    for (int i = 0; i < slices; ++i)
        for (int j = 0; j < slices / 2; ++j)
            quad(point(i,j), point(i,j+1), point(i+1,j+1), point(i+1,j));
    sphere = finish();

    const auto up = unit[1];
    const auto h = up * 0.5f;
    for (int i = 0; i < slices; ++i) {
        const auto a = radial(i);
        const auto b = radial(i+1);
        const auto p = a * 0.5f;
        const auto q = b * 0.5f;
        quad({p-h, a}, {p+h, a}, {q+h, b}, {q-h, b});
        data.insert(data.end(), {{h, up}, {q+h, up}, {p+h, up},
                                 {-h, -up}, {p-h, -up}, {q-h, -up}});
    }
    cylinder = finish();
    const QVector3D x(.5f,0,0), z(0,0,.5f);
    for (auto n : {up, -up}) {
        const auto v = n.y() * z;
        quad({-x-v,n}, {-x+v,n}, {x+v,n}, {x-v,n});
    }
    plane = finish();
}

const ModelGeometry* Geometry::find(const MeshRef& ref) const
{
    for (auto& model : models)
        if (model.source->ref==ref) return &model;
    return nullptr;
}

Range Geometry::entityMesh(const Entity& e) const{
    if(e.building&&(e.building->figure||e.building->appearance)){
        auto it=generated.find(e.id);
        return it==generated.end()?Range{}:it->second.all;
    }
    return mesh(e.mesh);
}

bool Geometry::syncFigures(const Scene& scene){
    std::map<Uuid,Generated> next;
    bool changed=false;
    for(auto& e:scene.entities())if(e.building&&(e.building->figure||e.building->appearance)){
        auto& def=next[e.id].definition;
        def=mapping::domain(*e.building);
        auto old=generated.find(e.id);
        auto& current=next[e.id];
        current.appearance=e.building->appearance;
        if(current.appearance)current.model=scene.modelMatrix(e.id);
        changed|=old==generated.end()||old->second.definition!=def||
            old->second.appearance!=current.appearance||old->second.model!=current.model;
    }
    decltype(styles) desired;
    for(auto& e:scene.entities())if(e.instance.appearance)desired[e.id]=e.instance.appearance;
    if(desired!=styles){
        styles=std::move(desired);styledSections.clear();instanceUV.clear();changed=true;
        for(auto& e:scene.entities())if(e.instance.appearance){
            auto model=find(e.mesh);if(!model)continue;
            auto& sections=styledSections[e.id];sections=model->sections;
            for(auto& [key,region]:mapping::regions(*model->source)){
                auto a=e.instance.appearance->resolve(key);
                bool custom=a.uv&&mapping::incompatibility(region,*a.uv).isEmpty();
                for(auto index:region.sections){
                    auto& section=sections.at(index);
                    section.overrideMaterial=a.material;
                    if(!custom&&!a.transform)continue;
                    section.uvFirst=int(instanceUV.size());
                    for(int i=0;i<section.range.count;++i){
                        auto q=data.at(section.range.first+i).uv;
                        mapping::UV uv{q.x(),q.y()};
                        int corner=i%3;
                        if(custom)uv=a.uv->chart[i/3][section.reversed&&corner?3-corner:corner];
                        if(a.transform)uv=mapping::transform(uv,*a.transform);
                        instanceUV.emplace_back(float(uv[0]),float(uv[1]));
                    }
                }
            }
        }
    }
    if(!changed&&next.size()==generated.size())return false;
    if(!generated.empty())data.resize(generated.begin()->second.all.first);
    generated=std::move(next);
    for(auto& entry:generated){
        auto& out=entry.second;
        auto g=figures::evaluate(*out.definition);
        auto pos=[&](size_t i){
            auto v=g.vertices[i];
            return QVector3D(v[0],v[1],v[2]);
        };
        std::map<const mapping::Application*,mapping::Chart> charts;
        if(out.appearance){
            mapping::verify(*out.appearance,g);
            out.faces.resize(g.faces.size());out.caps.resize(g.faces.size());
            for(auto& [target,app]:out.appearance->slotsByTarget){
                if(target>=0){
                    auto row=app.manual.empty()?mapping::project({g.vertices,{g.faces.at(target)}},app.projection,out.model).front():app.manual.at(target);
                    if(!app.manual.empty())for(auto& uv:row)uv=mapping::transform(uv,app.projection);
                    charts[&app].push_back(std::move(row));
                }else if(app.manual.empty())charts[&app]=mapping::project(g,app.projection,out.model);
                else{
                    auto& chart=charts[&app];chart=app.manual;
                    for(auto& row:chart)for(auto& uv:row)uv=mapping::transform(uv,app.projection);
                }
            }
        }
        std::map<size_t,QVector2D> custom;
        auto triangle=[&](size_t i,size_t j,size_t k){
            auto a=pos(i),b=pos(j),c=pos(k);
            auto n=QVector3D::normal(a,b,c);
            for(auto index:{i,j,k}){
                auto v=pos(index);
                QVector2D uv(v.x(),v.z());
                if(std::abs(n.y())<.5f)uv={std::abs(n.x())>.7f?v.z():v.x(),v.y()};
                if(!custom.empty())uv=custom.at(index);
                data.push_back({v,n,uv});
            }
        };
        out.all.first=int(data.size());
        for(bool top:{true,false}){
            Range& range=top?out.top:out.rest;
            range.first=int(data.size());
            for(auto& f:g.faces){
                if((f.region!=figures::Region::Side)!=top)continue;
                auto ids=f.loop;
                custom.clear();
                for(size_t i=0;i<f.uv.size();++i)custom[ids[i]]=QVector2D(f.uv[i][0],f.uv[i][1]);
                size_t index=&f-g.faces.data();
                if(out.appearance){
                    out.faces[index].first=int(data.size());out.caps[index]=top;
                    if(auto app=out.appearance->resolve(int(index),top)){
                        auto& chart=charts.at(app);
                        auto& row=chart.at(chart.size()==1?0:index);
                        for(size_t k=0;k<ids.size();++k)custom[ids[k]]=QVector2D(row[k][0],row[k][1]);
                    }
                }
                if(out.definition->direct||(f.region!=figures::Region::Side&&out.definition->base.shape==figures::Shape::Free)){
                    QVector3D n;
                    for(size_t j=2;j<ids.size();++j)n+=QVector3D::crossProduct(pos(ids[j-1])-pos(ids[0]),pos(ids[j])-pos(ids[0]));
                    int drop=0;
                    for(int k=1;k<3;++k)if(std::abs(n[k])>std::abs(n[drop]))drop=k;
                    int u=(drop+1)%3,v=(drop+2)%3;
                    auto side=[&](size_t i,size_t j,size_t k){
                        auto a=g.vertices[i],b=g.vertices[j],c=g.vertices[k];
                        return (b[u]-a[u])*(c[v]-a[v])-(b[v]-a[v])*(c[u]-a[u]);
                    };
                    double area=0;
                    for(size_t j=2;j<ids.size();++j)area+=side(ids[0],ids[j-1],ids[j]);
                    while(ids.size()>3){
                        bool found=false;
                        for(size_t j=0;j<ids.size();++j){
                            auto a=ids[(j+ids.size()-1)%ids.size()],b=ids[j],c=ids[(j+1)%ids.size()];
                            if(side(a,b,c)*area<=0)continue;
                            bool inside=false;
                            for(auto v:ids)if(v!=a&&v!=b&&v!=c&&side(a,b,v)*area>=0&&
                                side(b,c,v)*area>=0&&side(c,a,v)*area>=0)inside=true;
                            if(inside)continue;
                            triangle(a,b,c);
                            ids.erase(ids.begin()+j);
                            found=true;
                            break;
                        }
                        if(!found)break;
                    }
                }
                for(size_t j=2;j<ids.size();++j)triangle(ids[0],ids[j-1],ids[j]);
                if(out.appearance)out.faces[index].count=int(data.size())-out.faces[index].first;
            }
            range.count=int(data.size())-range.first;
        }
        out.all.count=int(data.size())-out.all.first;
    }
    return true;
}

void Geometry::append(std::shared_ptr<const StaticModel> source)
{
    if(!generated.empty()){
        data.resize(generated.begin()->second.all.first);
        generated.clear();
    }
    styles.clear();styledSections.clear();instanceUV.clear();
    ModelGeometry model;
    model.source = source;
    model.range.first = int(data.size());
    std::vector<Vertex> staging;
    QVector3D lo,hi;
    std::vector<QMatrix4x4> transforms;
    for (const auto& node : source->nodes) {
        QMatrix4x4 world(node.local.data());
        if (node.parent>=0) world = transforms.at(node.parent)*world;
        transforms.push_back(world);
        if (node.mesh<0) continue;
        const float det = world.determinant();
        if (!world.isAffine() || !std::isfinite(det) || det==0)
            throw std::runtime_error("Matriz de nodo singular o inválida");
        const auto normals = world.inverted().transposed();
        for (const auto& part : source->meshes.at(node.mesh).primitives) {
            Section section{{model.range.first+int(staging.size()),int(part.indices.size())},part.material,{}};
            section.reversed=det<0;
            for (size_t i=0;i<part.indices.size();i+=3) {
                Vertex tri[3];
                for (int j=0;j<3;++j) {
                    const auto& v = part.vertices.at(part.indices[i+(det<0 && j ? 3-j : j)]);
                    auto& dst = tri[j];
                    dst.position = world.map({v.position[0],v.position[1],v.position[2]});
                    dst.normal = normals.mapVector({v.normal[0],v.normal[1],v.normal[2]}).normalized();
                    dst.uv = {v.uv[0],v.uv[1]};
                    if (staging.empty() && !j) lo = hi = dst.position;
                    for (int k=0;k<3;++k) {
                        const float x = dst.position[k];
                        if (!std::isfinite(x) || std::abs(x)>1e6)
                            throw std::runtime_error("Coordenada de modelo fuera de rango");
                        lo[k] = std::min(lo[k],x);
                        hi[k] = std::max(hi[k],x);
                    }
                    section.center += dst.position;
                }
                const auto face = QVector3D::normal(tri[0].position,tri[1].position,tri[2].position);
                for (auto& v : tri) {
                    if (v.normal.isNull()) v.normal = face;
                    staging.push_back(v);
                }
            }
            section.center /= section.range.count;
            model.sections.push_back(section);
        }
    }
    model.center = (hi+lo)*.5f;
    model.radius = (hi-lo).length()*.5f;
    if (!(model.radius>0) || data.size()+staging.size()>8000000)
        throw std::runtime_error("Geometría vacía o límite de memoria del visor");
    model.range.count = int(staging.size());
    models.reserve(models.size()+1);
    data.insert(data.end(),staging.begin(),staging.end());
    models.push_back(std::move(model));
}

static bool visiblePixel(const StaticModel& model, const Material& mat, QVector2D uv)
{
    if (mat.alpha==Alpha::Opaque) return true;
    float alpha = mat.color[3];
    if (!std::isfinite(uv.x()) || !std::isfinite(uv.y())) return false;
    if (mat.image>=0) {
        const auto& im = model.images[mat.image];
        auto coord = [](float x,Wrap mode,int size) {
            if (mode==Wrap::Repeat) x -= std::floor(x);
            if (mode==Wrap::Mirror) x = std::abs(std::remainder(x,2.f));
            return std::min(size-1,int(std::clamp(x,0.f,1.f)*size));
        };
        const int index = coord(uv.y(),mat.wrapT,im.height)*im.width + coord(uv.x(),mat.wrapS,im.width);
        alpha *= im.rgba[index*4+3]/255.f;
    }
    return mat.alpha==Alpha::Mask ? alpha>=mat.cutoff : alpha>0;
}

Range Geometry::mesh(const MeshRef& ref) const
{
    if (ref == sample::plane) return plane;
    if (ref == sample::cube) return cube;
    if (ref == sample::sphere) return sphere;
    if (ref == sample::cylinder) return cylinder;
    if (auto* model = find(ref)) return model->range;
    return {};
}

Uuid Geometry::pick(const Scene& scene, const QMatrix4x4& vp, QPointF ndc,
              const std::unordered_set<Uuid>& hidden, QVector3D* point, bool includeMarkers,const Entity* preview) const
{
    // Segmento entre los planos de recorte. Su parámetro se conserva al
    // llevarlo a cada espacio local, incluso con escalas distintas.
    const auto inverse = vp.inverted();
    const auto nearPoint = inverse.map(QVector3D(ndc.x(), ndc.y(), -1));
    const auto farPoint = inverse.map(QVector3D(ndc.x(), ndc.y(), 1));
    float closest = 1;
    Uuid hit;
    const auto& entities=scene.entities();
    for(size_t index=0;index<entities.size()+(preview?1u:0u);++index){
        const bool transient=index==entities.size();
        const auto& entity=transient?*preview:entities[index];
        if (hidden.count(entity.id)) continue;
        auto range = entityMesh(entity);
        if(!range.count && !entity.mesh.resource.empty() && includeMarkers && !point)range=cube;
        bool ok;
        const auto world=transient?rootModelMatrix(entity):scene.modelMatrix(entity.id);
        const auto local = QMatrix4x4(world.data()).inverted(&ok);
        if (!ok || !range.count)
            continue;
        const auto origin = local.map(nearPoint);
        const auto ray = local.mapVector(farPoint - nearPoint);
        const auto* model = find(entity.mesh);
        size_t part = 0;
        for (int i = range.first; i < range.first + range.count; i += 3) {
            // Möller-Trumbore, con el mismo descarte de caras traseras que OpenGL.
            const auto& a = data[i].position;
            const auto ab = data[i+1].position - a;
            const auto ac = data[i+2].position - a;
            const auto p = QVector3D::crossProduct(ray, ac);
            const float det = QVector3D::dotProduct(ab, p);
            const Material* mat = nullptr;
            if (model) {
                while (part+1<model->sections.size() && i>=model->sections[part+1].range.first) ++part;
                mat = &model->source->materials[model->sections[part].material];
            }
            if (det==0 || (det<0 && !(mat && mat->twoSided)))
                continue;
            const auto offset = origin - a;
            const float u = QVector3D::dotProduct(offset, p)/det;
            const auto q = QVector3D::crossProduct(offset, ab);
            const float v = QVector3D::dotProduct(ray, q)/det;
            if (u < 0 || v < 0 || u + v > 1)
                continue;
            const float t = QVector3D::dotProduct(ac, q) / det;
            if (t >= 0 && t <= closest) {
                if (mat && !visiblePixel(*model->source,*mat,
                    (1-u-v)*data[i].uv + u*data[i+1].uv + v*data[i+2].uv)) continue;
                closest = t;
                hit = entity.id;
            }
        }
    }
    if (point && !hit.empty()) *point = nearPoint + closest * (farPoint - nearPoint);
    return hit;
}

} // namespace en

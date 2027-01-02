#include "scene/InstanceStyle.h"
#include "Preferences.h"
#include "Viewport.h"
#include "scene/Mapping.h"
#include "Tactical.h"
#include "scene/Spatial.h"
#include <QMenu>
#include "scene/SampleScene.h"

#include <QMouseEvent>
#include <QMimeData>
#include <QDragEnterEvent>
#include <cmath>
#include <algorithm>
#include <QPainter>
#include "Activation.h"
#include <QWheelEvent>
#include <cstddef>
#include <utility>

namespace en {
namespace {
constexpr auto vertexSource = R"(
#version 330 core
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec2 uv;
out vec2 texcoord;
uniform vec2 shift;
uniform vec2 tile;
uniform mat4 mvp;
uniform mat3 normals;
out vec3 n;
out vec2 ground;
void main() {
    gl_Position = mvp * vec4(position, 1.0);
    gl_Position.xy += shift * gl_Position.w;
    texcoord = uv;
    if(tile.x>0.0){
        vec2 p = abs(normal.y)>0.5 ? position.xz :
            vec2(abs(normal.z)>0.5 ? normal.z*position.x : -normal.x*position.z,-position.y);
        float c=cos(tile.y), s=sin(tile.y);
        texcoord = mat2(c,s,-s,c)*p*tile.x+0.5;
    }
    n = normals * normal;
    ground = position.xz;
}
)";

constexpr auto fragmentSource = R"(
#version 330 core
in vec2 texcoord;
uniform sampler2D baseMap;
uniform bool mapped;
uniform bool outline;
uniform float opacity;
uniform float cutoff;
uniform float glow;
uniform float visibility;
uniform vec3 aperture;
in vec3 n;
in vec2 ground;
uniform vec3 color;
uniform vec3 background;
uniform bool lit;
uniform bool grid;
out vec4 pixel;
void main() {
    if(aperture.z>0.0 && distance(gl_FragCoord.xy,aperture.xy)<aperture.z)discard;
    vec4 texel = mapped ? texture(baseMap, texcoord) : vec4(1.0);
    float alpha = texel.a * opacity;
    if (alpha < cutoff || (cutoff < 0.0 && alpha <= 0.0)) discard;
    vec3 rgb = color * texel.rgb;
    if (lit) {
        vec3 light = normalize(vec3(-0.45, 0.9, 0.65));
        float diffuse = dot(normalize(gl_FrontFacing ? n : -n), light);
        rgb *= 0.69 + 0.39 * diffuse;
    }
    rgb += glow * color * texel.rgb;
    if (grid)
        rgb = mix(rgb, background, smoothstep(4.0, 28.0, length(ground)));
    pixel = outline ? vec4(1.0,.79,.45,1.0) : vec4(rgb, visibility*(cutoff<0.0 ? alpha : 1.0));
}
)";

QVector3D rgb(QColor c)
{
    return {c.redF(), c.greenF(), c.blueF()};
}
} // namespace

Viewport::Viewport(const Scene& scene, QWidget* parent) : QOpenGLWidget(parent), scene_(scene)
{
    for(int i=0;i<4;i++)panes_[i].camera.setMode(View(i));
    setMinimumSize(320, 300);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    setAcceptDrops(true);
}

QSurfaceFormat Viewport::surfaceFormat()
{
    QSurfaceFormat format;
    format.setRenderableType(QSurfaceFormat::OpenGL);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setSamples(4);
    return format;
}

Viewport::~Viewport()
{
    if (context())
        releaseResources();
}

void Viewport::releaseResources()
{
    disconnect(context(), &QOpenGLContext::aboutToBeDestroyed, this, &Viewport::releaseResources);
    makeCurrent();
    textures_.clear(); finishes_.clear();
    vao_.destroy();
    vertices_.destroy();
    program_.reset();
    doneCurrent();
}

void Viewport::initializeGL()
{
    initializeOpenGLFunctions();
    connect(context(), &QOpenGLContext::aboutToBeDestroyed, this, &Viewport::releaseResources);
    program_ = std::make_unique<QOpenGLShaderProgram>();
    if (!program_->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexSource)
        || !program_->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentSource)
        || !program_->link() || !vertices_.create() || !vao_.create()) {
        qWarning() << "Error de inicialización OpenGL" << program_->log();
        return;
    }
    const auto& data = geometry_.data;
    QOpenGLVertexArrayObject::Binder binder(&vao_);
    vertices_.bind();
    vertices_.allocate(data.data(), int(data.size() * sizeof(Vertex)));
    dirty_=true;
    program_->enableAttributeArray(0);
    program_->enableAttributeArray(1);
    program_->setAttributeBuffer(0, GL_FLOAT, offsetof(Vertex, position), 3, sizeof(Vertex));
    program_->setAttributeBuffer(1, GL_FLOAT, offsetof(Vertex, normal), 3, sizeof(Vertex));
    program_->enableAttributeArray(2);
    program_->setAttributeBuffer(2, GL_FLOAT, offsetof(Vertex, uv), 2, sizeof(Vertex));
    vertices_.release();
}

void Viewport::restoreCamera(EditorCamera value){
    if(gameCamera){
        auto& r=*gameCamera;
        auto& id=r.active().identity;
        const CameraLimits* limits=nullptr;
        for(auto& e:scene_.entities())if(e.id==id&&e.camera&&e.camera->limits)limits=&*e.camera->limits;
        if(limits){
            auto dt=guard.clock.isValid()?std::min(.1,guard.clock.nsecsElapsed()/1e9):0.;
            guard.clock.start();
            value=constrain((*limits)[r.tactical],value,r.player,r.heading,dt);
            r.playback.blocked(guard.invalid||guard.blocked);
            if(!guard.invalid&&r.playback.pulses.empty())r.director.last=value;
        }else{
            guard.clock.invalidate();guard.previous=value;guard.invalid=guard.show=guard.silhouette=false;
            guard.changes.clear();guard.status="Cámara sin restricciones";guard.desired=guard.effective=value.view().inverted().map(QVector3D());
        }
    }
    camera_=value;setView(camera_.mode());
}

QMatrix4x4 Viewport::viewProjection() const
{
    QMatrix4x4 fit;fit.scale(float(1/frameScale),float(1/frameScale),1);
    return fit * camera_.projection(float(width()) / std::max(1,height())) * camera_.view();
}

template<class Program,class Cache>
static void drawAppearance(QOpenGLFunctions& gl,Program& program_,Cache& finishes_,const mapping::Surface& m,Range range){
    if(m.texture){
        auto& t=*m.texture;auto& png=t.image->png;
        auto& tex=finishes_[png];
        if(!tex)tex=std::make_unique<QOpenGLTexture>(QImage::fromData(
            QByteArray::fromBase64(QByteArray::fromStdString(png)),"PNG"));
        tex->bind(0);
        tex->setWrapMode(t.wrap==1?QOpenGLTexture::MirroredRepeat:t.wrap==2?
            QOpenGLTexture::ClampToEdge:QOpenGLTexture::Repeat);
        auto filter=t.smooth?QOpenGLTexture::Linear:QOpenGLTexture::Nearest;
        tex->setMagnificationFilter(filter);
        tex->setMinificationFilter(t.mips?(t.smooth?QOpenGLTexture::LinearMipMapLinear:
            QOpenGLTexture::NearestMipMapNearest):filter);
        program_->setUniformValue("mapped",true);
    }
    program_->setUniformValue("lit",!m.unlit);
    program_->setUniformValue("glow",float(m.emission));
    program_->setUniformValue("opacity",float(m.opacity));
    program_->setUniformValue("cutoff",m.alpha==2?-1.f:m.alpha==1?float(m.threshold):0.f);
    if(m.twoSided)gl.glDisable(GL_CULL_FACE);
    program_->setUniformValue("color",rgb(QColor(QString::fromStdString(m.color))));
    gl.glDrawArrays(GL_TRIANGLES,range.first,range.count);
    if(m.twoSided)gl.glEnable(GL_CULL_FACE);
    program_->setUniformValue("mapped",false);
    program_->setUniformValue("glow",0.f);
    program_->setUniformValue("lit",true);
    program_->setUniformValue("cutoff",0.f);
    program_->setUniformValue("opacity",1.f);
}

void Viewport::drawSection(const ModelGeometry& model, const Section& section, const QMatrix4x4& world)
{
    int first=section.range.first;
    // Draw the same vertex range with a separate stream of UVs, then restore the VAO.
    auto attributes=[&](bool custom){
        vertices_.bind();
        int off=custom?int(section.range.first*sizeof(Vertex)):0;
        program_->setAttributeBuffer(0,GL_FLOAT,off+offsetof(Vertex,position),3,sizeof(Vertex));
        program_->setAttributeBuffer(1,GL_FLOAT,off+offsetof(Vertex,normal),3,sizeof(Vertex));
        if(custom)program_->setAttributeBuffer(2,GL_FLOAT,int(geometry_.data.size()*sizeof(Vertex)+section.uvFirst*sizeof(QVector2D)),2,sizeof(QVector2D));
        else program_->setAttributeBuffer(2,GL_FLOAT,offsetof(Vertex,uv),2,sizeof(Vertex));
        vertices_.release();
    };
    if(section.uvFirst>=0){attributes(true);first=0;}
    if(section.overrideMaterial){
        program_->setUniformValue("mvp",viewProjection()*world);
        program_->setUniformValue("normals",world.normalMatrix());
        auto& m=*section.overrideMaterial;
        drawAppearance(*this,program_,finishes_,m,{first,section.range.count});
        if(section.uvFirst>=0)attributes(false);
        return;
    }
    const auto& mat = model.source->materials.at(section.material);
    const auto& c = mat.color;
    program_->setUniformValue("mvp",viewProjection()*world);
    program_->setUniformValue("normals",world.normalMatrix());
    program_->setUniformValue("lit",!mat.unlit);
    program_->setUniformValue("color",QVector3D(std::sqrt(c[0]),std::sqrt(c[1]),std::sqrt(c[2])));
    program_->setUniformValue("opacity",c[3]);
    program_->setUniformValue("cutoff",mat.alpha==Alpha::Mask ? mat.cutoff :
                                      mat.alpha==Alpha::Blend ? -1.f : 0.f);
    program_->setUniformValue("mapped",mat.image>=0);
    if (mat.image>=0) {
        const auto& image = model.source->images.at(mat.image);
        auto& texture = textures_[&image];
        if (!texture) {
            QImage pixels(image.rgba.data(),image.width,image.height,QImage::Format_RGBA8888);
            texture = std::make_unique<QOpenGLTexture>(pixels);
        }
        texture->bind(0);
        auto wrap = [](Wrap mode) {
            return mode==Wrap::Clamp ? QOpenGLTexture::ClampToEdge :
                   mode==Wrap::Mirror ? QOpenGLTexture::MirroredRepeat : QOpenGLTexture::Repeat;
        };
        texture->setWrapMode(QOpenGLTexture::DirectionS,wrap(mat.wrapS));
        texture->setWrapMode(QOpenGLTexture::DirectionT,wrap(mat.wrapT));
    }
    if (mat.twoSided) glDisable(GL_CULL_FACE);
    glDrawArrays(GL_TRIANGLES,first,section.range.count);
    if(section.uvFirst>=0)attributes(false);
    if (mat.twoSided) glEnable(GL_CULL_FACE);
    program_->setUniformValue("mapped",false);
    program_->setUniformValue("cutoff",0.f);
}

bool Viewport::hitsCharacter(const Entity& actor,QPointF point)const
{
    const QPointF ndc(2*point.x()/width()-1,1-2*point.y()/height());
    return geometry_.pick(scene_,viewProjection(),ndc,hidden_,nullptr,false,&actor)==actor.id;
}

#include "ViewportAreas.inl"
void Viewport::paintPane()
{
    auto full=[&]{
        glDisable(GL_SCISSOR_TEST);
        auto s=QOpenGLWidget::size()*devicePixelRatioF();
        glViewport(0,0,s.width(),s.height());
    };
    const QVector3D background = rgb(QColor("#191f2b"));
    glClearColor(background.x(), background.y(), background.z(), 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (!ready()) {
        full();QPainter painter(this);clipPane(painter);
        painter.setPen(Qt::white);
        painter.drawText(rect(), Qt::AlignCenter, tr("No se pudo inicializar OpenGL 3.3."));
        return;
    }

    const auto vp = viewProjection();
    // Solo los ejes y las mallas escriben profundidad para que la cuadrícula
    // no compita con ellos en ninguno de los planos de edición.
    glDisable(GL_DEPTH_TEST);
    if((current_==0||enlarged_)&&geometry_.syncFigures(scene_))dirty_=true;
    if (dirty_) {
        vertices_.bind();
        int base=int(geometry_.data.size()*sizeof(Vertex));
        int extra=int(geometry_.instanceUV.size()*sizeof(QVector2D));
        vertices_.allocate(base+extra);
        vertices_.write(0,geometry_.data.data(),base);
        if(extra)vertices_.write(base,geometry_.instanceUV.data(),extra);
        vertices_.release();
        dirty_ = false;
    }
    vao_.bind();
    program_->bind();
    auto treatment=[&](VisualChange effect){
        program_->setUniformValue("visibility",effect.opacity);
        QVector3D aperture;
        if(effect.clip){
            auto point=vp*QVector4D(guard.favored,1);
            if(point.w()>0)aperture=QVector3D((1+point.x()/point.w())*width()*.5,
                (1+point.y()/point.w())*height()*.5,guard.cut)*devicePixelRatioF();
        }
        program_->setUniformValue("aperture",aperture);
    };
    treatment({});
    auto draw = [&](Range range, GLenum mode, QColor color) {
        program_->setUniformValue("color", rgb(color));
        glDrawArrays(mode, range.first, range.count);
    };
    program_->setUniformValue("background", background);
    program_->setUniformValue("lit", false);
    if (grid_) {
        auto grid = vp;
        auto mode=camera_.mode();
        auto level=panes_[current_].level;
        if(mode==View::Front)grid.translate(0,0,level);
        else if(mode==View::Side)grid.translate(level,0,0);
        else if(!asset_)grid.translate(0,level,0);
        if(!snap_&&(!asset_||placement_.mode!=PlacementMode::Grid))grid.scale(panes_[current_].pitch);
        if (asset_ && placement_.mode != PlacementMode::Surface&&mode!=View::Front&&mode!=View::Side) {
            grid.translate(0, placement_.height, 0);
            if (placement_.mode == PlacementMode::Grid) grid.scale(placement_.step);
        } else if (camera_.mode() == View::Front)
            grid.rotate(90, 1, 0, 0);
        else if (camera_.mode() == View::Side)
            grid.rotate(90, 0, 0, 1);
        if(asset_&&placement_.mode==PlacementMode::Grid&&(mode==View::Front||mode==View::Side))grid.scale(placement_.step);
        if (snap_ > 0 && (!asset_ || placement_.mode != PlacementMode::Grid))
            grid.scale(snap_);
        program_->setUniformValue("mvp", grid);
        program_->setUniformValue("grid", true);
        draw(geometry_.grid, GL_LINES, QColor("#384356"));
        draw(geometry_.majorGrid, GL_LINES, QColor("#526078"));
        program_->setUniformValue("grid", false);
    }
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    program_->setUniformValue("mvp", vp);
    if (axes_)
        for (int i = 0; i < 3; ++i)
            draw(geometry_.axes[i], GL_LINES, axisColors[i]);

    glEnable(GL_CULL_FACE);
    struct Batch {
        const ModelGeometry* model;
        const Section* section;
        QMatrix4x4 world;
        float depth;
        VisualChange effect{};
        Range primitive{};
        QColor color{};
        const Construction* building=nullptr;

    };
    for(auto it=finishes_.begin();it!=finishes_.end();){
        auto used=std::any_of(scene_.entities().begin(),scene_.entities().end(),[&](auto& e){
            if(e.instance.appearance)for(auto& entry:e.instance.appearance->bindings){
                auto m=entry.second.material;
                if(m&&m->texture&&m->texture->image->png==it->first)return true;
            }
            if(e.building&&e.building->appearance)
                for(auto& [target,app]:e.building->appearance->slotsByTarget)
                    if(app.material->texture&&app.material->texture->image->png==it->first)return true;
            return e.building&&(e.building->faces[0].png==it->first||e.building->faces[1].png==it->first);
        });
        if(!used)it=finishes_.erase(it);
        else ++it;
    }
    // Geometry emits the unit cube in -X,+X,-Y,+Y,-Z,+Z order.
    auto solid=[&](Range range,QColor color,const Construction* b,bool blendPass=false,bool forced=false){
        if(!b){draw(range,GL_TRIANGLES,color);return;}
        const Geometry::Generated* shape=nullptr;
        if(b->figure||b->appearance)for(auto& entry:geometry_.generated)
            if(entry.second.all.first==range.first)shape=&entry.second;
        if((b->figure||b->appearance)&&!shape)return;
        if(shape&&b->appearance){
            for(int i=0;i<int(shape->faces.size());++i){
                bool cap=shape->caps[i];
                auto app=b->appearance->resolve(i,cap);
                if(!app)continue;
                auto& m=*app->material;
                if((forced||m.alpha==2)!=blendPass)continue;
                drawAppearance(*this,program_,finishes_,m,shape->faces[i]);
            }
            if(blendPass&&!forced)return;
        }
        for(int side=0;side<(shape?2:6);++side){
            auto& m=b->faces[shape?side:(side==(b->wall?5:3)?0:1)];
            if(!m.png.empty()){
                auto& tex=finishes_[m.png];
                if(!tex){
                    auto bytes=QByteArray::fromBase64(QByteArray::fromStdString(m.png));
                    tex=std::make_unique<QOpenGLTexture>(QImage::fromData(bytes,"PNG"));
                    tex->setWrapMode(QOpenGLTexture::Repeat);
                }
                tex->bind(0);
                tex->setWrapMode(QOpenGLTexture::Repeat);
                tex->setMagnificationFilter(QOpenGLTexture::Linear);
                tex->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
                program_->setUniformValue("mapped",true);
                program_->setUniformValue("tile",QVector2D(m.repeat/m.scale,qDegreesToRadians(m.degrees)));
            }
            auto tint=QColor(QString::fromStdString(m.tint));
            if(shape&&b->appearance){
                for(int i=0;i<int(shape->faces.size());++i)
                    if(shape->caps[i]==(side==0)&&!b->appearance->resolve(i,side==0))draw(shape->faces[i],GL_TRIANGLES,tint);
            }else draw(shape?(side?shape->rest:shape->top):Range{range.first+side*6,6},GL_TRIANGLES,tint);
            program_->setUniformValue("mapped",false);
            program_->setUniformValue("tile",QVector2D());
        }
    };
    std::vector<Batch> transparent, selected;
    auto submit=[&](const ModelGeometry& imported,const QMatrix4x4& model,bool highlight,VisualChange effect=VisualChange{},Uuid id={}){
        auto it=geometry_.styledSections.find(id);
        for(const auto& part:it==geometry_.styledSections.end()?imported.sections:it->second){
            Batch batch{&imported,&part,model,(camera_.view()*model).map(part.center).z()};
            batch.effect=effect;
            if(highlight)selected.push_back(batch);
            if(effect.opacity<1||(part.overrideMaterial?part.overrideMaterial->alpha==2:imported.source->materials[part.material].alpha==Alpha::Blend))
                transparent.push_back(batch);
            else drawSection(imported,part,model);
        }
    };
    for (const auto& item : scene_.entities()) {
        if(gameCamera?!prefs::layer(this,"visual"):!(panes_[current_].layers&1))continue;
        if (hidden_.count(item.id)||guard.absent.count(item.id)) continue;
        VisualChange effect;
        if(auto change=guard.changes.find(item.id);change!=guard.changes.end())effect=change->second;
        if(effect.opacity<=0)continue;
        treatment(effect);
        auto mesh = geometry_.entityMesh(item);
        const bool missing=!mesh.count && !item.mesh.resource.empty();
        if(missing)mesh=geometry_.mesh(sample::cube);
        if (!mesh.count)
            continue;
        const QColor color(missing ? "#ff24af" : item.mesh == sample::cube ? "#74aaff" :
                           item.mesh == sample::sphere ? "#b69bf7" : "#61d5c7");
        QMatrix4x4 model(scene_.modelMatrix(item.id).data());
        if(!gameCamera&&panes_[current_].style){
            program_->setUniformValue("mvp",vp*model);
            program_->setUniformValue("normals",model.normalMatrix());
            program_->setUniformValue("lit",true);
            auto tint=selection_.count(item.id)?QColor("#ffcb73"):QColor("#b0bdce");
            using Polygon=void(QOPENGLF_APIENTRYP )(GLenum,GLenum);
            auto polygon=reinterpret_cast<Polygon>(context()->getProcAddress("glPolygonMode"));
            bool wire=polygon&&panes_[current_].style==2;
            if(wire)polygon(GL_FRONT_AND_BACK,GL_LINE);
            if(auto modelData=geometry_.find(item.mesh)){
                for(auto& section:modelData->sections)draw(section.range,GL_TRIANGLES,tint);
            }else draw(mesh,GL_TRIANGLES,tint);
            if(wire)polygon(GL_FRONT_AND_BACK,GL_FILL);
            continue;
        }
        if (auto* imported = geometry_.find(item.mesh)) {
            submit(*imported,model,selection_.count(item.id),effect,item.id);
            continue;
        }
        bool needsBlend=false;
        if(item.building&&item.building->appearance)
            for(auto& [target,app]:item.building->appearance->slotsByTarget)needsBlend|=app.material->alpha==2;
        if(effect.opacity<1||needsBlend){
            transparent.push_back({nullptr,nullptr,model,(camera_.view()*model).map(QVector3D{}).z(),effect,mesh,color,item.building?&*item.building:nullptr});
            if(effect.opacity<1)continue;
        }
        program_->setUniformValue("mvp", vp * model);
        program_->setUniformValue("normals", model.normalMatrix());
        program_->setUniformValue("lit", true);
        solid(mesh,color,item.building?&*item.building:nullptr);
        if (selection_.count(item.id)) {
            // Las caras traseras ampliadas dibujan el contorno sin tocar el modelo.
            glCullFace(GL_FRONT);
            model.scale(1.035f);
            program_->setUniformValue("mvp", vp * model);
            program_->setUniformValue("lit", false);
            draw(mesh, GL_TRIANGLES, QColor("#ffcb73"));
            glCullFace(GL_BACK);
        }
    }
    treatment({});
    auto drawSurfaces=[&](QPainter& painter){
        auto overlay=[&](const Support& v,bool preview){
            auto world=evaluated(scene_,v);
            auto shape=[&](const Ring& r,QColor c){
                auto poly=screenRing(r);
                if(poly.isEmpty())return;
                painter.setPen(QPen(c,preview?3:2));
                c.setAlpha(preview?90:48);painter.setBrush(c);painter.drawPolygon(poly);
            };
            if(gameCamera?prefs::layer(this,"supports"):(panes_[current_].layers&2))shape(world.points,preview?QColor("#ffee45"):QColor("#35e3cb"));
            if(gameCamera?prefs::layer(this,"cuts"):(panes_[current_].layers&4))for(auto& cut:world.cuts)shape(cut.points,cut.hole?QColor("#ff5682"):QColor("#ffab36"));
        };
        painter.save();
        for(auto& v:scene_.space.supports)
            if(filterLevel.empty()||filterLevel==v.level)overlay(v,false);
        if(draft)overlay(*draft,true);
        painter.restore();
        if(tactical&&(gameCamera||(panes_[current_].layers&8)))tactical->draw(painter);
    };
    // Draw the movement guides under the actor, retaining the opaque scene's
    // depth buffer. Transparent sections still share the same sorted pass.
    auto actor=tactical?tactical->character():nullptr;
    if(actor){
        glDisable(GL_CULL_FACE);glDisable(GL_DEPTH_TEST);
        program_->release();vao_.release();
        {full();QPainter painter(this);clipPane(painter);drawSurfaces(painter);}
        viewportGL();vao_.bind();program_->bind();
        glDisable(GL_BLEND);glEnable(GL_CULL_FACE);glEnable(GL_DEPTH_TEST);
        glDepthMask(GL_TRUE);glDepthFunc(GL_LEQUAL);
        if(auto model=geometry_.find(actor->mesh))
            submit(*model,QMatrix4x4(rootModelMatrix(*actor).data()),false);
    }
    glDepthMask(GL_FALSE);
    if (!transparent.empty()) {
        std::sort(transparent.begin(),transparent.end(),[](auto& a,auto& b){ return a.depth<b.depth; });
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        for(auto& batch:transparent){
            treatment(batch.effect);
            if(batch.model)drawSection(*batch.model,*batch.section,batch.world);
            else{
                program_->setUniformValue("mvp",vp*batch.world);
                program_->setUniformValue("normals",batch.world.normalMatrix());
                program_->setUniformValue("lit",true);
                solid(batch.primitive,batch.color,batch.building,true,batch.effect.opacity<1);
            }
        }
        treatment({});
        glDisable(GL_BLEND);
    }
    if(guard.silhouette){
        const Entity* subject=actor;
        auto id=guard.target.empty()?previewSubject:guard.target;
        if(!id.empty()){
            subject=nullptr;
            for(auto& e:scene_.entities())if(e.id==id&&!hidden_.count(id)&&!guard.absent.count(id)&&
                (!guard.changes.count(id)||guard.changes.at(id).opacity>0))subject=&e;
        }
        if(subject&&(!gameCamera||subject==actor||prefs::layer(this,"visual"))){
            auto matrix=QMatrix4x4((subject==actor?rootModelMatrix(*actor):scene_.modelMatrix(subject->id)).data());
            glDepthFunc(GL_GREATER);
            program_->setUniformValue("outline",true);
            if(auto imported=geometry_.find(subject->mesh)){
                for(auto& section:geometry_.styledSections.count(subject->id)?geometry_.styledSections.at(subject->id):imported->sections)drawSection(*imported,section,matrix);
            }else{
                program_->setUniformValue("mvp",vp*matrix);
                draw(geometry_.entityMesh(*subject),GL_TRIANGLES,Qt::white);
            }
            program_->setUniformValue("outline",false);
            glDepthFunc(GL_LEQUAL);
        }
    }
    if (!selected.empty()) {
        // Silueta en pantalla, independiente del origen del modelo y de sus nodos.
        glEnable(GL_STENCIL_TEST);
        glClear(GL_STENCIL_BUFFER_BIT);
        glStencilFunc(GL_ALWAYS,1,255);
        glStencilOp(GL_KEEP,GL_KEEP,GL_REPLACE);
        glColorMask(false,false,false,false);
        for (auto& batch : selected) drawSection(*batch.model,*batch.section,batch.world);
        glColorMask(true,true,true,true);
        glStencilFunc(GL_NOTEQUAL,1,255);
        program_->setUniformValue("outline",true);
        for (auto offset : {QVector2D(4.f/width(),0),QVector2D(0,4.f/height()),
                            QVector2D(-4.f/width(),0),QVector2D(0,-4.f/height())}) {
            program_->setUniformValue("shift",offset);
            for (auto& batch : selected) drawSection(*batch.model,*batch.section,batch.world);
        }
        program_->setUniformValue("shift",QVector2D());
        program_->setUniformValue("outline",false);
        glDisable(GL_STENCIL_TEST);
    }
    glDepthMask(GL_TRUE);
    const auto preview = current_==active_?target():std::optional<QVector3D>{};
    if (preview) {
        QMatrix4x4 model;
        model.translate(*preview);
        // Native unit extrusions start at their construction plane.
        if(asset_->mesh==sample::cube||asset_->mesh==sample::cylinder)model.translate(0,.5f,0);
        program_->setUniformValue("mvp", vp * model);
        program_->setUniformValue("normals", model.normalMatrix());
        program_->setUniformValue("lit", true);
        glDisable(GL_DEPTH_TEST);
        glEnable(GL_BLEND);
        glBlendColor(0,0,0,.68f);
        glBlendFunc(GL_CONSTANT_ALPHA, GL_ONE_MINUS_CONSTANT_ALPHA);
        if (geometry_.find(asset_->mesh)) glDisable(GL_CULL_FACE);
        draw(geometry_.mesh(asset_->mesh), GL_TRIANGLES, QColor("#64ffbf"));
        glDisable(GL_BLEND);
    }
    glDisable(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
    program_->release();
    vao_.release();
    full();QPainter painter(this);clipPane(painter);
    if(!actor)drawSurfaces(painter);
    if(!gameCamera&&!previewCamera&&(panes_[current_].layers&16))cameraGuides(&painter);
    if(gameCamera){
        auto& d=gameCamera->director;
        auto& play=gameCamera->playback;
        if(play.rail||!play.requests.empty()||!play.pulses.empty()){
            QString message=QString("Presentación · %1 contextos · %2 efectos").arg(play.requests.size()).arg(play.pulses.size());
            if(auto& a=play.rail)message+=QString(" · %1 % · %2").arg(int(100*a->time/a->total)).arg(a->paused?"Pausa":"Avance");
            message+=" · "+play.status;
            painter.fillRect(QRect(10,45,width()-20,28),QColor("#101426"));
            painter.setPen(Qt::white);painter.drawText(20,64,painter.fontMetrics().elidedText(message,Qt::ElideRight,width()-44));
        }
        if(d.opacity>0)painter.fillRect(rect(),QColor(0,0,0,int(d.opacity*255)));
        if(d.debug){
            drawZones(scene_,vp,size(),&painter,{},hidden_,selection_,true);
            painter.fillRect(QRect(10,10,width()-20,31),QColor("#101426"));
            painter.setPen(Qt::white);
            QString label=d.reason;
            if(d.running)label+=QString(" · %1 %").arg(int(d.elapsed*100/d.blend.seconds));
            painter.drawText(22,31,label);
        }
    }
    if(gameCamera){
        if(guard.invalid)painter.fillRect(rect(),QColor("#111924"));
        guard.draw(painter,vp,size());
    }
    if (axes_) {
        painter.save();
        drawCompass(painter, camera_.view());
        painter.restore();
    }
    if (asset_) {
        QString label = asset_->name + tr("   ·   Esc para salir");
        if (preview)
            label = asset_->name + QString("   X %1   Y %2   Z %3").arg(preview->x(),0,'f',2)
                .arg(preview->y(),0,'f',2).arg(preview->z(),0,'f',2);
        else if (cursorPoint_) label = tr("Sin posición válida   ·   Esc para salir");
        QRect badge(10+hudMargins.left(),height()-40-hudMargins.bottom(),painter.fontMetrics().horizontalAdvance(label)+24,30);
        painter.fillRect(badge, QColor("#101521"));
        painter.setPen(cursorPoint_ && !preview ? QColor("#ff9f99") : QColor("#83f5ca"));
        painter.drawText(badge, Qt::AlignCenter, label);
    } else if (brush_!=Brush::Entity) drawSketch(painter);
    else if (!selected_.empty()) {
        if(drag_&&!attachedTo_.isEmpty()){
            QColor color(aligned_&&!precisionMove_?"#83f5ca":"#ffcc68");
            auto guide=screenRing(magneticGuide_);
            painter.setPen(QPen(color,4));
            painter.drawPolyline(guide);
            painter.setBrush(QColor("#101926"));
            for(auto p:guide)painter.drawEllipse(p,6,6);
            painter.fillRect(QRect(8,height()-46,width()-16,36),QColor("#101926"));
            painter.setPen(color);
            painter.drawText(16,height()-23,painter.fontMetrics().elidedText(attachedTo_,Qt::ElideRight,width()-32));
        }
        Manipulator(scene_, selected_, tool_, vp, size()).draw(painter, drag_ ? drag_->axis() : hover_);
    }
}

void Viewport::drawCompass(QPainter& painter, const QMatrix4x4& view)
{
    painter.setRenderHint(QPainter::Antialiasing);
    painter.translate(width() - 60, 60);
    auto font = painter.font();
    font.setBold(true);
    painter.setFont(font);
    for (int i = 0; i < 3; ++i) {
        const QPointF dir(view(0, i), -view(1, i));
        painter.setPen(QPen(axisColors[i], 2));
        painter.drawLine(QPointF{}, dir * 29);
        painter.drawText(QRectF(-9, -9, 18, 18).translated(dir * 41),
                         Qt::AlignCenter, QString("XYZ").at(i));
    }
}

void Viewport::select(const Uuid& id, const std::unordered_set<Uuid>& selection,
                const std::unordered_set<Uuid>& hidden)
{
    if (id != selected_ && drag_)
        finishGesture();
    highlight(-1);
    selected_ = id;
    selection_ = selection;
    hidden_ = hidden;
    update();
}

void Viewport::frameSelection()
{
    if (!selected_.empty() && gesture_ == Gesture::Idle) {
        highlight(-1);
        QMatrix4x4 world(scene_.modelMatrix(selected_).data());
        if (auto* model = geometry_.find(scene_.entity(selected_).mesh)) {
            world.translate(model->center);
            world.scale(1.2f*model->radius*std::max(1.f,float(height())/width()));
        }
        camera_.frame(world);
        update();
    }
}

void Viewport::resetCamera()
{
    if (gesture_ != Gesture::Idle)
        return;
    highlight(-1);
    camera_ = EditorCamera{};
    emit viewChanged(camera_.mode());
    update();
}

void Viewport::setView(View mode)
{
    finishGesture();
    highlight(-1);
    camera_.setMode(mode);
    emit viewChanged(mode);
    update();
}

void Viewport::setTool(Tool tool)
{
    cancelPlacement();
    finishGesture();
    highlight(-1);
    setBrush(Brush::Entity);
    tool_ = tool;
    update();
}

void Viewport::setSnap(double interval)
{
    drawingStep_=interval;
    snap_ = interval;
    if (drag_ && tool_ == Tool::Move)
        emit transformPreview(selected_, dragTransform(lastMouse_));
    update();
}

void Viewport::showGrid(bool visible)
{
    grid_ = visible;
    update();
}

void Viewport::showAxes(bool visible)
{
    axes_ = visible;
    update();
}

void Viewport::configure(Placement options)
{
    placement_ = options;
    update();
}

void Viewport::arm(const Asset* asset)
{
    if (dragging()) return;
    setBrush(Brush::Entity);
    asset_ = asset;
    cursorPoint_.reset();
    setCursor(Qt::CrossCursor);
    update();
}

void Viewport::cancelPlacement()
{
    if (!asset_) return;
    asset_ = nullptr;
    cursorPoint_.reset();
    unsetCursor();
    emit placementEnded();
    update();
}

std::optional<QVector3D> Viewport::target() const
{
    if (!asset_ || !cursorPoint_ || !rect().contains(cursorPoint_->toPoint())) return {};
    const QPointF ndc(2*cursorPoint_->x()/width()-1, 1-2*cursorPoint_->y()/height());
    const auto vp = viewProjection();
    QVector3D p;
    if (placement_.mode == PlacementMode::Surface) {
        if (geometry_.pick(scene_, vp, ndc, hidden_, &p).empty()) return {};
    } else {
        const auto inv = vp.inverted();
        const auto origin = inv.map(QVector3D(ndc.x(), ndc.y(), -1));
        const auto delta = inv.map(QVector3D(ndc.x(), ndc.y(), 1)) - origin;
        if(camera_.mode()==View::Front||camera_.mode()==View::Side){
            p=planePoint(*cursorPoint_);
            if(placement_.mode==PlacementMode::Grid&&placement_.step>0)
                for(int i=0;i<3;i++)if(i!=(camera_.mode()==View::Front?2:0))
                    p[i]=std::round(p[i]/placement_.step)*placement_.step;
        }else{
        if (std::abs(delta.y()) < 1e-5f || placement_.step <= 0) return {};
        const float t = (placement_.height - origin.y()) / delta.y();
        if (t < 0 || t > 1) return {};
        p = origin + t * delta;
        p.setY(placement_.height);
        if (placement_.mode == PlacementMode::Grid) {
            const float step = placement_.step;
            p.setX(std::round(p.x()/step)*step);
            p.setZ(std::round(p.z()/step)*step);
        }
        }
    }
    for (int i=0; i<3; ++i)
        if (!std::isfinite(p[i]) || std::abs(p[i]) > 9999) return {};
    return p;
}

bool Viewport::confirm(QPointF point, bool drop)
{
    cursorPoint_ = point;
    update();
    const auto p = target();
    if (!p) return false;
    emit placed(*asset_, *p);
    if (drop || !placement_.continuous) cancelPlacement();
    return true;
}

void Viewport::dragEnterEvent(QDragEnterEvent* e)
{
    if (dragging() || !(e->possibleActions() & Qt::CopyAction)) return;
    for (const auto& asset : catalog_) {
        if (e->mimeData()->data(assetMime) != asset.key()) continue;
        arm(&asset);
        dragMoveEvent(e);
        return;
    }
}

void Viewport::dragMoveEvent(QDragMoveEvent* e)
{
    if (!asset_) return;
    cursorPoint_ = (e->position()-area(active_).topLeft());
    e->setDropAction(Qt::CopyAction);
    e->accept();
    update();
}

void Viewport::dragLeaveEvent(QDragLeaveEvent*)
{
    cancelPlacement();
}

void Viewport::dropEvent(QDropEvent* e)
{
    if (asset_ && e->mimeData()->data(assetMime) == asset_->key() && confirm((e->position()-area(active_).topLeft()), true)) {
        e->setDropAction(Qt::CopyAction);
        e->accept();
    }
    cancelPlacement();
}


void Viewport::mousePressEvent(QMouseEvent* event)
{
    if(previewCamera){
        if(event->button()==Qt::LeftButton){
            auto p=(event->position()-area(active_).topLeft());
            emit selectionRequested(geometry_.pick(scene_,viewProjection(),
                {2*p.x()/width()-1,1-2*p.y()/height()},hidden_));
        }
        return;
    }
    if (gesture_ != Gesture::Idle)
        return;
    if(moving_)return;
    if(tactical && (panes_[active_].layers&8) && !asset_ && brush_==Brush::Entity && event->button()==Qt::LeftButton &&
       event->modifiers()==Qt::NoModifier && tactical->pick((event->position()-area(active_).topLeft())))return;
    if(brush_!=Brush::Entity&&event->button()==Qt::LeftButton&&!(event->modifiers()&Qt::AltModifier)){
        setFocus();sketchPress((event->position()-area(active_).topLeft()));return;
    }
    if(!asset_&&event->button()==Qt::LeftButton&&event->modifiers()==Qt::ShiftModifier){
        QMenu menu;
        for(auto& v:scene_.space.supports)if((filterLevel.empty()||filterLevel==v.level)&&
            screenRing(evaluated(scene_,v).points).containsPoint((event->position()-area(active_).topLeft()),Qt::OddEvenFill)){
            auto a=menu.addAction(QString::fromStdString(v.name+" · "+v.id));
            a->setData(QString::fromStdString(v.id));
        }
        if(auto a=menu.exec(event->globalPosition().toPoint()))emit surfaceRequested(a->data().toString().toStdString());
        return;
    }
    if(!asset_&&event->button()==Qt::LeftButton&&event->modifiers()==Qt::ControlModifier){
        auto inv=viewProjection().inverted();
        float x=2*(event->position()-area(active_).topLeft()).x()/width()-1,y=1-2*(event->position()-area(active_).topLeft()).y()/height();
        auto a=inv.map(QVector3D(x,y,-1)),d=inv.map(QVector3D(x,y,1))-a;
        if(std::abs(d.y())>1e-7f){
            auto p=a-d*(a.y()/d.y());
            emit supportAt({p.x(),0,p.z()});
        }
        return;
    }
    lastMouse_ = (event->position()-area(active_).topLeft());
    button_ = event->button();
    highlight(-1);
    if (button_ == Qt::MiddleButton || button_ == Qt::RightButton) {
        gesture_ = Gesture::Pan;
    } else if (button_ == Qt::LeftButton && event->modifiers().testFlag(Qt::AltModifier)) {
        gesture_ = Gesture::Orbit;
    } else if (button_ == Qt::LeftButton) {
        if (asset_) {
            button_ = Qt::NoButton;
            confirm(lastMouse_, false);
            return;
        }
        const auto vp = viewProjection();
        Manipulator gizmo(scene_, selected_, tool_, vp, size());
        const int axis = gizmo.hit(lastMouse_);
        if (axis >= 0) {
            gesture_ = Gesture::Transform;
            drag_ = std::move(gizmo);
            drag_->begin(axis, lastMouse_);
            update();
        } else {
            gesture_ = Gesture::Select;
            const QPointF ndc(2*lastMouse_.x()/width() - 1, 1 - 2*lastMouse_.y()/height());
            auto cameraId=(panes_[active_].layers&16)?cameraGuides(nullptr,lastMouse_):Uuid{};
            emit selectionRequested(cameraId.empty()?geometry_.pick(scene_,vp,ndc,hidden_,nullptr,true):cameraId);
        }
    }
}

void Viewport::highlight(int axis)
{
    if (hover_ != axis) {
        hover_ = axis;
        update();
    }
}

void Viewport::movePointer(QPointF point)
{
    const auto delta = point - lastMouse_;
    if (delta.isNull())
        return;
    lastMouse_ = point;
    if (gesture_ == Gesture::Orbit) {
        const auto mode = camera_.mode();
        camera_.orbit(delta);
        if (mode != camera_.mode())
            emit viewChanged(camera_.mode());
    } else if (gesture_ == Gesture::Pan) {
        camera_.pan(delta, height());
    } else if (gesture_ == Gesture::Transform) {
        emit transformPreview(selected_, dragTransform(point));
    } else {
        return;
    }
    update();
}

void Viewport::mouseMoveEvent(QMouseEvent* event)
{
    if (asset_) {
        cursorPoint_ = (event->position()-area(active_).topLeft());
        update();
        if (gesture_ == Gesture::Idle) return;
    }
    if (gesture_ == Gesture::Idle) {
        if(brush_!=Brush::Entity){sketchMove((event->position()-area(active_).topLeft()));return;}
        if (!selected_.empty())
            highlight(Manipulator(scene_, selected_, tool_, viewProjection(), size()).hit((event->position()-area(active_).topLeft())));
    } else if (event->buttons().testFlag(button_)) {
        movePointer((event->position()-area(active_).topLeft()));
    } else {
        finishGesture();
    }
}

void Viewport::mouseReleaseEvent(QMouseEvent* event)
{
    if(moving_&&event->button()==Qt::LeftButton){sketchRelease((event->position()-area(active_).topLeft()));return;}
    if (event->button() == button_) {
        movePointer((event->position()-area(active_).topLeft()));
        finishGesture();
    }
}

void Viewport::finishGesture()
{
    gesture_ = Gesture::Idle;
    button_ = Qt::NoButton;
    if (drag_) {
        const auto before = drag_->initial();
        drag_.reset();
        emit transformFinished(selected_, before, scene_.entity(selected_).local);
        attachedTo_.clear();precisionMove_.reset();contactWarning_.clear();magneticGuide_.clear();aligned_=false;
        update();
    }
}

bool Viewport::event(QEvent* event)
{
    if(route(event))return true;
    if (event->type() == QEvent::WindowDeactivate || event->type() == QEvent::UngrabMouse)
        {finishGesture();if(moving_)resetSketch();}
    return QOpenGLWidget::event(event);
}

void Viewport::leaveEvent(QEvent* event)
{
    highlight(-1);
    cursorPoint_.reset();
    update();
    QOpenGLWidget::leaveEvent(event);
}

void Viewport::wheelEvent(QWheelEvent* event)
{
    if(previewCamera)return;
    if (gesture_ != Gesture::Idle) {
        event->accept();
        return;
    }
    highlight(-1);
    camera_.zoom(event->angleDelta().y() / 120.f);
    update();
}

} // namespace en

#pragma once
#include <map>

#include "Assets.h"
#include "scene/Figures.h"
#include "GameCamera.h"
#include "Guard.h"
#include "Geometry.h"
#include "Manipulator.h"
#include "scene/Scene.h"

#include <QOpenGLBuffer>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLWidget>
#include <memory>
#include <deque>
#include <QOpenGLTexture>
#include <optional>

namespace en {
class TacticalPanel;
class RampInspector;

class Viewport final : public QOpenGLWidget, protected QOpenGLFunctions {
    Q_OBJECT
public:
    explicit Viewport(const Scene& scene, QWidget* parent = nullptr);
    ~Viewport() override;
    static QSurfaceFormat surfaceFormat();
    void select(const Uuid& id, const std::unordered_set<Uuid>& selection,
                const std::unordered_set<Uuid>& hidden);
    void frameSelection();
    GameSettings gameSettings;
    std::optional<GameCamera> gameCamera;
    Guard guard;
    Uuid previewSubject;
    EditorCamera constrain(const ViewRules& p,EditorCamera desired,QVector3D player,double heading,double dt){
        return guard.solve(scene_,geometry_,p,desired,player,heading,dt);
    }
    void resetCamera();
    double frameScale=1;
    QMargins hudMargins;
    QMatrix4x4 displayMatrix()const{return viewProjection();}
    EditorCamera camera() const { return camera_; }
    void restoreCamera(EditorCamera value);
    void showGrid(bool visible);
    void showAxes(bool visible);
    void setView(View mode);
    void setTool(Tool tool);
    void setSnap(double interval);
    bool dragging() const { return drag_.has_value() || moving_.has_value(); }
    bool ready() const { return program_ && program_->isLinked() && vao_.isCreated(); }

    const std::deque<Asset>& catalog() const { return catalog_; }
    bool imported(const MeshRef& mesh) const {return geometry_.find(mesh)!=nullptr;}
    bool hitsCharacter(const Entity& actor,QPointF point)const;
    void copyModelsTo(Viewport&) const;
    void resetModels();
    QMap<QByteArray,QPixmap> icons;
    QPixmap registerModel(QString name, std::shared_ptr<const StaticModel> model);
    void arm(const Asset* asset);
    void configure(Placement options);
    void cancelPlacement();
    bool placing() const { return asset_ != nullptr; }

    std::optional<Support> draft;
    Uuid filterLevel;
    TacticalPanel* tactical=nullptr;
    bool previewCamera=false;
    Uuid cameraGuides(QPainter*,QPointF={}) const;
    Ring candidate(const Entity&,bool approximate) const;
    QPolygonF screenRing(const Ring&) const;
signals:
    void modelsChanged();
    void brushChanged();
    void supportEdited(Support);
    void figureRequested(Point a, Point b);
    void buildRequested(bool wall, Point a, Point b);
    void surfaceRequested(Uuid);
    void supportAt(Point);
    void placed(const Asset& asset, QVector3D position);
    void placementEnded();
    void selectionRequested(const Uuid& id);
    void viewChanged(View mode);
    void transformPreview(const Uuid& id, const Transform& value);
    void transformFinished(const Uuid& id, const Transform& before, const Transform& after);

protected:
    void dragEnterEvent(QDragEnterEvent*) override;
    void dragMoveEvent(QDragMoveEvent*) override;
    void dragLeaveEvent(QDragLeaveEvent*) override;
    void dropEvent(QDropEvent*) override;
    void initializeGL() override;
    void paintGL() override;
    void keyPressEvent(QKeyEvent*) override;
    void mouseDoubleClickEvent(QMouseEvent*) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;
    bool event(QEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    friend class MainWindow;
    friend class RampInspector;
    RampInspector* rampInspector_=nullptr;
    enum class Brush { Entity, Select, Surface, Figure, Slab, Wall, Rectangle, Square, Ramp, EdgeRamp, Hole, Exclusion };
    Brush brush_=Brush::Entity;
    struct WorkPlane {double height=0; Uuid level, surface;};
    WorkPlane start_,end_{2,{},{}};
    Uuid support_;
    Ring path_;
    std::optional<Point> cursor3_;
    std::optional<Support> moving_;
    int contour_=0,vertex_=0;
    QString conflict_;
    const Support* findSupport(const Uuid&) const;
    figures::Shape profile_=figures::Shape::Free;
    void setBrush(Brush,figures::Shape profile=figures::Shape::Free);
    bool cutting()const{return brush_==Brush::Hole||brush_==Brush::Exclusion;}
    Support withCut(const Ring&,Uuid)const;
    Ring profileRing(Point,Point,double,double,double,int,double,bool)const;
    void resetSketch();
    void drawSketch(QPainter&);
    void sketchPress(QPointF);
    void sketchMove(QPointF);
    void sketchFinish();
    void sketchRelease(QPointF);
    Transform dragTransform(QPointF);
    bool attachEdges_=false;
    int attractionPixels_=10;
    Ring magneticGuide_;
    std::optional<std::pair<Uuid,Transform>> precisionMove_;
    QString contactWarning_;
    bool aligned_=false;
    QString attachedTo_;
    double drawingStep_=0;
    Point projectPoint(QPointF);
    void publishSupport(Support);
    bool drawingFigure() const {return profile_!=figures::Shape::Free||brush_==Brush::Figure||brush_==Brush::Slab||brush_==Brush::Wall||brush_==Brush::Rectangle||brush_==Brush::Square;}
    void confirmFigure(Point);
    void confirmRamp(double);
    void releaseResources();
    void drawCompass(QPainter& painter, const QMatrix4x4& view);
    QMatrix4x4 viewProjection() const;
    void finishGesture();
    void movePointer(QPointF point);
    void highlight(int axis);

    const Scene& scene_;
    Uuid selected_; // Único objetivo habilitado para el manipulador.
    std::unordered_set<Uuid> selection_, hidden_;
    EditorCamera camera_;
    struct Pane {
        EditorCamera camera;
        bool grid=true, axes=true;
        float snap=0;
        int style=0, layers=31;
        double level=0, pitch=1;
    };
    Pane panes_[4];
    int countViews_=1, active_=0, current_=0, splitter_=0;
    bool enlarged_=false, measuring_=false;
    double splitX_=.5,splitY_=.5;
    std::optional<QVector3D> ruler_;
    QString distance_;
    QRect area(int index) const;
    void storePane();
    void loadPane(int);
    void paintPane();
    bool route(QEvent*);
    void viewportGL();
    void clipPane(QPainter&);
    QVector3D planePoint(QPointF)const;
public:
    void views(int count);
    int viewCount()const{return countViews_;}
    int activePane()const{return active_;}
    QSize size()const{return area(current_).size();}
    int width()const{return size().width();}
    int height()const{return size().height();}
    QRect rect()const{return QRect(QPoint(),size());}
    QVariantMap workspace();
    void restoreWorkspace(QVariantMap);
private:
    enum class Gesture { Idle, Select, Orbit, Pan, Transform };
    Gesture gesture_ = Gesture::Idle;
    Qt::MouseButton button_ = Qt::NoButton;
    Tool tool_ = Tool::Move;
    std::optional<Manipulator> drag_;
    int hover_ = -1;
    float snap_ = 0;
    QPointF lastMouse_;
    bool grid_ = true;
    bool axes_ = true;
    Geometry geometry_;
    std::deque<Asset> catalog_{assets().begin(),assets().end()};
    std::unordered_map<const ImageData*,std::unique_ptr<QOpenGLTexture>> textures_;
    std::map<std::string,std::unique_ptr<QOpenGLTexture>> finishes_;
    bool dirty_ = false;
    void drawSection(const ModelGeometry& model, const Section& section, const QMatrix4x4& world);
    Placement placement_;
    const Asset* asset_ = nullptr;
    std::optional<QPointF> cursorPoint_;
    std::optional<QVector3D> target() const;
    bool confirm(QPointF point, bool drop);
    std::unique_ptr<QOpenGLShaderProgram> program_;
    QOpenGLBuffer vertices_;
    QOpenGLVertexArrayObject vao_;
};

} // namespace en

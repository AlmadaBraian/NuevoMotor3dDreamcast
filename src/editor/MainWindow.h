#pragma once

#include "Hierarchy.h"
#include "store/Store.h"
class QLineEdit;
class QCheckBox;
#include <QMainWindow>
#include <optional>
#include <QUndoStack>

class QDoubleSpinBox;
class QLabel;
class QTreeWidget;
class QTreeWidgetItem;
class QToolButton;

namespace en {
class Viewport;
void refreshConstruction(Scene&);

class MainWindow final : public QMainWindow {
public:
    explicit MainWindow(Scene& scene);

    bool switchProject(QString root);
    void catalogs();
private:
    Store store_;
    QString sceneName_;
    QWidget* scenes_=nullptr;
    void sceneActions(QMenu*);
    void showScenes();
    void refreshSceneStatus();
    bool leaveScene();
    bool saveActive();
    void createScene(bool demo=false);
    void activateScene(Uuid id={});
    void rememberView();
    void restoreView();
    QString problem(const Entity&) const;
    Uuid destination_;
    QWidget* manager_=nullptr;
    void projectActions(QMenu*);
    void reloadLibrary();
    void closeEvent(QCloseEvent*) override;
    Uuid chooseCatalog();
    struct State {
        Scene scene;
        Ids selection, hidden, locked;
    };
    class StateCommand;
    class TransformCommand;
    State state() const;
    void push(State next);
    void restore(const State& state);
    void replaceScene(bool sample);
    void entityActions(QMenu* file);
    void manage(const QString& operation);
    void moveUnder(const Uuid& parent);
    void filter();
    void rebuild();
    void sync();
    bool editable() const;
    Ids selection_, hidden_, locked_;
    QMenu* entities_;
    QLineEdit* search_;
    QCheckBox *visible_, *lock_;
    QLabel* count_;
    QWidget* library_ = nullptr;
    void openLibrary();
    void instantiate(const QString& name, const MeshRef& mesh, Vec3 position);
    void spatialEditor(Uuid id={},std::optional<Point> point={});
    QWidget* cameraTools_=nullptr;
    void cameraInspector();
    void openTemplates();
    void zoneInspector(bool create);
    void addCamera(bool demo);
    void createActions();
    void spatialTools();
    void materialStudio();
    bool freshAppearanceProject_=false;
    void constructionTools();
    void constructionDialog(Entity, bool);
    void figureDialog(Entity, bool);
    QWidget* createHierarchy();
    QWidget* createInspector();
    void select(const Uuid& id);
    void edit(int group, int axis, double value);
    void refreshFields();
    void apply(const Uuid& id, const Transform& local);
    void commit(const Uuid& id, const Transform& before, const Transform& after);

    Scene& scene_;
    Uuid selected_;
    Viewport* viewport_;
    QUndoStack history_;
    QToolButton* viewButton_;
    QTreeWidget* tree_;
    std::unordered_map<Uuid, QTreeWidgetItem*> rows_;
    QLabel* name_;
    QLabel* mesh_;
    QDoubleSpinBox* fields_[3][3];
};

} // namespace en

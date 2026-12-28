#include "Playtest.h"
#include "Tactical.h"
#include "Viewport.h"
#include <QtWidgets>

namespace en {
namespace {
class GameWindow final : public QDialog {
    const Scene scene;
    const Uuid project;
    const EditorCamera camera;
    std::optional<PlaySetup> setup;
    Viewport* view;
    QWidget* footer=nullptr;
    QLabel* state;
    QPushButton* pause;
    bool paused=false;

    void setPaused(bool on){
        paused=on;
        view->tactical->suspend(on);
        view->setEnabled(!on);
        footer->setEnabled(!on);
        pause->setText(on?"Reanudar":"Pausar");
        state->setText(on?"Ⅱ   PAUSA":"●   EN JUEGO");
        state->setStyleSheet(on?"color:#ffd483;font-weight:bold":"color:#65efd0;font-weight:bold");
        if(!on)view->setFocus();
    }
    void restart(){
        if(footer){
            auto old=view->tactical;view->tactical=nullptr;
            delete old;
            delete footer;
        }
        view->restoreCamera(camera);
        footer=new QWidget(this);footer->setObjectName("playHud");
        auto hud=new QHBoxLayout(footer);hud->setContentsMargins(16,8,16,8);hud->setSpacing(8);
        layout()->addWidget(footer);
        view->tactical=makeTactical(*view,scene,project);
        view->tactical->setParent(footer);
        view->tactical->hide();
        view->tactical->beginGame(setup?&*setup:nullptr,hud);
        setPaused(false);
        view->update();
    }
public:
    GameWindow(QWidget* owner,Viewport& editor,const Scene& source,const Uuid& id)
        :QDialog(owner),scene(source),project(id),camera(editor.camera()){
        if(editor.tactical)setup=editor.tactical->capture();
        setObjectName("playtest");setWindowTitle("Enlace Nocturno · Prueba de juego");
        setWindowFlag(Qt::WindowMaximizeButtonHint);
        setWindowModality(Qt::ApplicationModal);
        setAttribute(Qt::WA_DeleteOnClose);
        setStyleSheet(R"(
            QDialog#playtest { background:#111824; }
            #playHud { background:#1b283a; }
            QPushButton { padding:7px 14px; border:1px solid #405574; border-radius:5px; background:#25364e; color:#edf4ff; }
            QPushButton:hover { background:#365276; }
            QPushButton:disabled {color:#7f8ca1;}
            QPushButton#stopGame { color:#ffb7aa; border-color:#974e54; }
            QPushButton#switchMode { background:#126461; }
        )");
        auto layout=new QVBoxLayout(this);layout->setContentsMargins(0,0,0,0);layout->setSpacing(0);
        auto bar=new QHBoxLayout;layout->addLayout(bar);bar->setContentsMargins(16,9,16,9);bar->setSpacing(8);
        state=new QLabel;state->setObjectName("gameState");bar->addWidget(state);
        bar->addStretch();
        auto button=[&](QString title,QString key){
            auto b=new QPushButton(title);b->setObjectName(key);b->setAutoDefault(false);
            b->setFocusPolicy(Qt::NoFocus);bar->addWidget(b);return b;
        };
        pause=button("Pausar","pauseGame");
        auto reset=button("Reiniciar","restartGame");
        auto stop=button("Detener","stopGame");
        connect(pause,&QPushButton::clicked,this,[this]{setPaused(!paused);});
        connect(reset,&QPushButton::clicked,this,[this]{restart();});
        connect(stop,&QPushButton::clicked,this,&QDialog::reject);
        auto escape=new QShortcut(QKeySequence(Qt::Key_Escape),this);
        connect(escape,&QShortcut::activated,pause,&QPushButton::click);
        view=new Viewport(scene,this);layout->addWidget(view,1);
        view->setObjectName("gameViewport");
        view->setAcceptDrops(false);view->showAxes(false);view->showGrid(false);
        editor.copyModelsTo(*view);
        resize(owner->size().boundedTo(owner->screen()->availableGeometry().size()*.93));
        restart();
    }
    ~GameWindow()override{
        view->tactical=nullptr;
        delete footer;
        delete view;
    }
};
}
void openPlaytest(QWidget* owner,Viewport& view,const Scene& scene,const Uuid& project){
    if(owner->findChild<QDialog*>("playtest"))return;
    try{
        auto game=new GameWindow(owner,view,scene,project);
        if(auto source=view.tactical){
            source->suspend(true);
            QObject::connect(game,&QDialog::finished,source,[source]{source->suspend(false);});
        }
        game->show();
        game->activateWindow();
        game->findChild<Viewport*>()->setFocus();
    }catch(const std::exception& error){
        QMessageBox::warning(owner,"Ejecutar juego",QString::fromUtf8(error.what()));
    }
}
} // namespace en

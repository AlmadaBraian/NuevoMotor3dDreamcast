#include "Preferences.h"
#include "Playtest.h"
#include "CameraMemory.h"
#include "PresentationUi.h"
#include "CameraManager.h"
#include "Tracking.h"
#include "Activation.h"
#include "Controls.h"
#include "store/Store.h"
#include "Tactical.h"
#include "Viewport.h"
#include "DisplayUi.h"
#include <QtWidgets>

namespace en {
namespace {
class GameWindow final : public QDialog {
    const Scene scene;
    const Uuid project;
    GameSettings settings;
    CameraMemory memory;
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
        view->guard=Guard{};
        memory=CameraMemory{};memory.defaults=settings;
        view->gameCamera.emplace();
        view->gameCamera->settings=settings;
        view->restoreCamera(view->gameCamera->pose());
        footer=new QWidget(this);footer->setObjectName("playHud");
        auto hud=new QHBoxLayout(footer);hud->setContentsMargins(16,8,16,8);hud->setSpacing(8);
        layout()->addWidget(footer);
        view->tactical=makeTactical(*view,scene,project);
        view->tactical->setParent(footer);
        view->tactical->hide();
        view->tactical->beginGame(setup?&*setup:nullptr,hud);
        installNavigation(*view,scene);
        setPaused(false);
        view->update();
    }
public:
    GameWindow(QWidget* owner,Viewport& editor,const Scene& source,const Uuid& id)
        :QDialog(owner),scene(source),project(id),settings(editor.gameSettings){
        // The temporary controls retain their last fixed focus when changing style.
        for(auto& p:settings.modes)if(p.style!=CameraStyle::Fixed)p.focus={};
        for(const auto& e:scene.entities())if(e.camera)
            for(int i=0;i<2;++i)if(e.camera->assigned[i])settings.modes[i]=authoredCamera(scene,e,i);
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
        if(!scene.shows.empty()){
            auto show=button("Presentación","showPanel");
            connect(show,&QPushButton::clicked,this,[this]{
                bool resume=!paused;
                if(resume)setPaused(true);
                simulationPanel(this,*view->gameCamera,scene);
                if(resume)setPaused(false);
            });
        }
        auto memoryButton=button("Estado","memoryPanel");
        connect(memoryButton,&QPushButton::clicked,this,[this]{
            bool resume=!paused;
            if(resume)setPaused(true);
            memory.panel(this,scene,*view->gameCamera);
            view->restoreCamera(view->gameCamera->pose());
            if(resume)setPaused(false);
        });
        auto simulate=button("Objetivos","simulateTargets");
        connect(simulate,&QPushButton::clicked,this,[this]{
            bool resume=!paused;
            if(resume)setPaused(true);
            simulation(this,*view->gameCamera);
            if(resume)setPaused(false);
        });
        auto layers=button("Visualización","gameLayers");
        auto guards=button("Límites","guardPanel");
        connect(guards,&QPushButton::clicked,this,[this]{
            bool resume=!paused;
            if(resume)setPaused(true);
            guardPanel(this,*view,scene);
            view->restoreCamera(view->gameCamera->pose());
            if(resume)setPaused(false);
        });
        auto requests=button("Solicitudes","directorPanel");
        connect(requests,&QPushButton::clicked,this,[this]{
            bool resume=!paused;
            if(resume)setPaused(true);
            inspectDirector(this,*view->gameCamera,scene);
            view->restoreCamera(view->gameCamera->pose());
            if(resume)setPaused(false);
        });
        auto controls=button("Controles","activeControls");
        pause=button("Pausar","pauseGame");
        connect(controls,&QPushButton::clicked,this,[this]{
            bool resume=!paused;
            if(resume)setPaused(true);
            showActiveControls(*view,scene);
            if(resume)setPaused(false);
        });
        auto reset=button("Reiniciar","restartGame");
        auto stop=button("Detener","stopGame");
        connect(pause,&QPushButton::clicked,this,[this]{setPaused(!paused);});
        connect(reset,&QPushButton::clicked,this,[this]{restart();});
        connect(stop,&QPushButton::clicked,this,&QDialog::reject);
        auto escape=new QShortcut(QKeySequence(Qt::Key_Escape),this);
        connect(escape,&QShortcut::activated,pause,&QPushButton::click);
        view=new Viewport(scene,this);playDisplay(layout,view,settings.inputs.displays);
        view->setObjectName("gameViewport");
        view->setAcceptDrops(false);view->showAxes(false);view->showGrid(false);
        prefs::layers(layers,view);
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
void gamePages(QTabWidget* tabs,GameSettings& config,const Scene& scene,Store& store){
    for(int i=0;i<2;++i){
        auto& p=config.modes[i];
        auto page=new QWidget;
        tabs->addTab(page,i?"Movimiento táctico":"Exploración libre");
        auto form=new QFormLayout(page);
        auto style=new QComboBox;
        style->setObjectName(i?"tacticalStyle":"freeStyle");
        style->addItems({"Fija","Seguimiento","Orbital"});
        style->setCurrentIndex(int(p.style));
        form->addRow("Cámara",style);
        auto field=[&](QString name,double value,double lo,double hi,QString suffix,auto apply){
            auto spin=new QDoubleSpinBox;
            spin->setRange(lo,hi);spin->setDecimals(3);spin->setValue(value);
            spin->setSuffix(suffix);spin->setSingleStep(suffix=="°"?5:.25);
            form->addRow(name,spin);
            QObject::connect(spin,&QDoubleSpinBox::valueChanged,page,apply);
            return spin;
        };
        field("Distancia",p.distance,.25,500," m",[&p](double v){p.distance=v;});
        field("Altura sobre el foco",p.height,-500,500," m",[&p](double v){p.height=v;});
        field("Orientación horizontal",p.yaw,-360,360,"°",[&p](double v){p.yaw=v;});
        field("Inclinación",p.pitch,-89,89,"°",[&p](double v){p.pitch=v;});
        field("Campo de visión vertical",p.fov,10,120,"°",[&p](double v){p.fov=v;});
        auto fixed=new QWidget;
        auto row=new QHBoxLayout(fixed);row->setContentsMargins(0,0,0,0);
        for(int j=0;j<3;++j){
            auto spin=new QDoubleSpinBox;
            spin->setRange(-1e7,1e7);spin->setDecimals(3);spin->setValue(p.focus[j]);
            spin->setPrefix(QString("XYZ").mid(j,1)+" ");
            row->addWidget(spin);
            QObject::connect(spin,&QDoubleSpinBox::valueChanged,page,[&p,j](double v){p.focus[j]=float(v);});
        }
        form->addRow("Foco fijo (m)",fixed);
        auto hint=new QLabel;
        form->addRow(hint);
        auto select=[&p,fixed,hint](int n){
            p.style=CameraStyle(n);fixed->setEnabled(!n);
            hint->setText(n==0?"Vista inmóvil hacia el foco indicado.":n==1?
                "Sigue al personaje · Rueda para acercar o alejar.":
                "Arrastrá con el botón derecho para girar · Rueda para zoom.");
        };
        select(style->currentIndex());
        QObject::connect(style,&QComboBox::currentIndexChanged,page,select);
        if(!i){
            auto frame=new QComboBox;
            frame->setObjectName("movementFrame");
            frame->addItems({"Escenario","Cámara","Personaje al iniciar el gesto"});
            frame->setCurrentIndex(int(config.frame));
            form->addRow("WASD y flechas respecto de",frame);
            auto hold=new QCheckBox("Mantener dirección hasta volver a neutro al girar la cámara");
            hold->setChecked(config.hold);hold->setEnabled(frame->currentIndex()==1);
            form->addRow(hold);
            QObject::connect(frame,&QComboBox::currentIndexChanged,page,[&,hold](int n){
                config.frame=DirectionFrame(n);hold->setEnabled(n==1);
            });
            QObject::connect(hold,&QCheckBox::toggled,page,[&](bool on){config.hold=on;});
        }else form->addRow(new QLabel("Seleccioná el destino con un clic sobre la casilla proyectada."));
    }
    controlPage(tabs,config,scene,store.project.readable);
    projectPage(tabs,config.inputs.director);
    memoryPage(tabs,config,store.project.readable);
}
void bindGameSettings(QDialog& dialog,QDialogButtonBox* buttons,GameSettings& config,Viewport& editor,Store& store){
    QObject::connect(buttons,&QDialogButtonBox::accepted,&dialog,[&]{
        try{
            config.inputs.frame=int(config.frame);config.inputs.hold=config.hold;
            Displays::read(config.inputs.displays.encode());
            auto updated=input::encode(config.inputs);
            if(store.project.readable&&updated!=input::encode(editor.gameSettings.inputs))
                store.saveInputs(updated);
            dialog.accept();
        }catch(const std::exception& ex){
            QMessageBox::warning(&dialog,"No se pudieron guardar las entradas",QString::fromUtf8(ex.what()));
        }
    });
    QObject::connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
}
void configureGameCamera(QWidget* owner,Viewport& editor,const Scene& scene,Store& store){
    auto config=editor.gameSettings;
    QDialog dialog(owner);
    auto layout=new QVBoxLayout(&dialog);
    auto tabs=new QTabWidget(&dialog);
    gamePages(tabs,config,scene,store);
    displayPage(tabs,config.inputs.displays,scene);
    auto buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    bindGameSettings(dialog,buttons,config,editor,store);
    cameraManager(dialog,tabs,layout,buttons,{},0,store.project.readable);
    if(dialog.exec()==QDialog::Accepted)editor.gameSettings=config;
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

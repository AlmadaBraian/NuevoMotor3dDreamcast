#include "editor/MainWindow.h"
#include "editor/Tactical.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "scene/SampleScene.h"
#include <QtWidgets>
#include <QTest>
#include <QSignalSpy>
#include <iostream>
using namespace en;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(false)
static void run(){
    auto base=sample::makeScene();auto list=base.entities();
    auto demo=cameraDemo();for(auto e:demo.entities())list.push_back(e);
    Scene scene(demo.id(),list);scene.space=demo.space;
    MainWindow w(scene);w.resize(1460,870);w.show();
    CHECK(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    auto menu=w.findChild<QMenu*>("viewMenu");CHECK(menu);
    QMenu* display=nullptr;
    for(auto a:menu->actions())if(a->text()=="Vista activa")display=a->menu();
    CHECK(display);
    auto choose=[&](QMenu* m,QString name){
        QAction* a=nullptr;
        for(auto entry:m->actions())if(entry->text()==name)a=entry;
        CHECK(a);
        QSignalSpy fired(a,&QAction::triggered);
        m->popup(w.mapToGlobal(QPoint(10,80)));
        CHECK(QTest::qWaitForWindowExposed(m));
        CHECK(m->isVisible() && QApplication::activePopupWidget()==m);
        auto point=m->actionGeometry(a).center();
        CHECK(m->actionAt(point)==a);
        QTest::mouseClick(m,Qt::LeftButton,{},point);
        CHECK(QTest::qWaitFor([&]{return !m->isVisible() && !fired.empty();},2000));
        CHECK(fired.size()==1);
    };
    auto toggle=w.findChild<QToolButton*>("tacticalToggle");toggle->click();
    auto status=w.findChild<QLabel*>("tacticalStatus");
    w.findChild<QPushButton*>("tacticalRun")->click();
    CHECK(QTest::qWaitFor([&]{return status->text().contains("casillas");},12000));
    toggle->click();QTest::qWait(300);
    auto shot=[&]{return v->grabFramebuffer();};
    for(int n:{1,2,4}){
        w.findChild<QAction*>("views"+QString::number(n))->trigger();
        QTest::qWait(150);
        auto sz=static_cast<QWidget*>(v)->size();
        auto point=QPoint(n>1?sz.width()*3/4:sz.width()/2,n==4?sz.height()/4:sz.height()/2);
        QTest::mouseClick(v,Qt::MiddleButton,{},point);
        v->setView(View::Perspective);
        auto verify=[&](QMenu* m,QString label){
            auto old=shot();choose(m,label);auto next=shot();
            std::cout<<n<<" "<<label.toStdString()<<" active="<<v->activePane()<<" changed="<<(old!=next)<<std::endl;
            if(n>1){
                QRect inactive(0,0,old.width()/2-2,old.height()/2-2);
                CHECK(old.copy(inactive)==next.copy(inactive));
            }
            QRect body(2,40,old.width()-4,old.height()/n*std::min(n,2)-72);
            CHECK(old.copy(body)!=next.copy(body));
        };
        for(auto label:{"Alámbrico","Sólido","Texturizado"})verify(display,label);
        for(auto label:{"Geometría visual","Superficies de movimiento","Restricciones","Capa de cuadrícula táctica","Guías de cámaras"}){
            verify(display,label);verify(display,label);
        }
        for(auto label:{"Cuadrícula","Ejes"}){verify(display,label);verify(display,label);}
    }
    auto trigger=[&](QString text){
        for(auto a:w.findChildren<QAction*>())if(a->text()==text){a->trigger();return;}
        throw std::runtime_error(text.toStdString());
    };
    trigger("Seleccionar superficies");
    auto sz=static_cast<QWidget*>(v)->size();
    QTest::mouseClick(v,Qt::MiddleButton,{},QPoint(sz.width()/4,sz.height()*3/4));
    v->setView(View::Perspective);
    for(auto label:{"Alámbrico","Sólido","Superficies de movimiento","Restricciones","Capa de cuadrícula táctica","Cuadrícula","Ejes"}){
        auto at=QPoint(sz.width()/4,sz.height()/4);
        QTest::mouseClick(v,Qt::MiddleButton,{},QPoint(sz.width()/4,sz.height()*3/4));
        auto old=shot();
        QMouseEvent move(QEvent::MouseMove,at,v->mapToGlobal(at),Qt::NoButton,Qt::NoButton,{});
        QApplication::sendEvent(v,&move);
        choose(display,label);
        auto frame=shot();
        QRect target(5,frame.height()/2+36,frame.width()/2-10,frame.height()/2-90);
        bool changed=frame.copy(target)!=old.copy(target);
        std::cout<<"hover "<<label<<" active="<<v->activePane()<<" changed="<<changed<<std::endl;
        CHECK(v->activePane()==2&&changed);
    }
    w.close();
}
int main(int argc,char**argv){
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir dir;CHECK(dir.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,dir.path());
    app.setProperty("conPreferences",true);
    try{run();}catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 1;}
}
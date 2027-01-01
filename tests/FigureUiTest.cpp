#include "editor/MainWindow.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include "scene/Figures.h"
#include "scene/SampleScene.h"
#include "grid/Motion.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>

using namespace en;
#define check(ok) checkLine((ok),__LINE__)
static void checkLine(bool ok,int line){
    if(!ok){std::cerr<<"Falló la comprobación de figura"<<" en línea "<<line<<std::endl;std::exit(1);}
}

static void oblique(){
    auto uid=[](){return QUuid::createUuid().toString(QUuid::WithoutBraces).toStdString();};
    auto triangle=[&](Ring r,float x){
        Entity e{uid(),"Triángulo",{},sample::cube,{}};
        auto d=std::make_shared<figures::Definition>();
        d->base.shape=figures::Shape::Free;d->base.outline=r;
        e.building.emplace().figure=d;
        e.local.position[0]=x;
        return e;
    };
    auto left=triangle({{-1,0,-1},{1,0,-1},{-1,0,1}},-1);
    auto right=triangle({{1,0,-1},{1,0,1},{-1,0,1}},0);
    Scene scene(uid(),{left,right});
    for(auto& e:scene.entities())
        scene.space.supports.push_back({uid(),e.id,{},e.name,"face",figures::topFace(*e.building->figure),{}});
    MainWindow w(scene);
    w.resize(1280,800);w.show();w.activateWindow();
    check(QTest::qWaitForWindowExposed(&w));
    auto v=w.findChild<Viewport*>();
    v->setView(View::Top);v->selectionRequested(left.id);
    for(auto a:w.findChildren<QAction*>())if(a->text()=="Anclar"&&!a->isChecked())a->trigger();
    w.findChild<QSpinBox*>("magnetRadius")->setValue(45);
    auto line=v->screenRing({{-1,0,0},{0,0,0}});
    auto from=line[0].toPoint()+QPoint(48,0),to=line[1].toPoint()+QPoint(51,0);
    QTest::mousePress(v,Qt::LeftButton,{},from);
    check(v->dragging());
    QMouseEvent move(QEvent::MouseMove,QPointF(to),QPointF(v->mapToGlobal(to)),Qt::NoButton,Qt::LeftButton,{});
    QApplication::sendEvent(v,&move);
    QTest::mouseRelease(v,Qt::LeftButton,{},to);
    check(scene.entity(left.id).local.constructed.has_value());
    check(scene.entity(right.id).local.position==right.local.position);
    auto proof=grid::prepareCertified(scene,"preview",{1,1});
    // Non-quadrilateral snapshots carry the exact outline separately.
    // Check every point against the integer fixture before testing edgeContact.
    for(auto& p:proof){
        check(p.ready()&&p.outline.size()==3);
        for(size_t i=0;i<3;++i)for(int axis=0;axis<3;++axis)
            check(p.outline[i][axis]==p.definition.points[i][axis]);
        if(p.vertices.empty()){
            for(auto v:p.outline)p.vertices.push_back(v);
            p.bounds.resize(3);
        }
    }
    bool certified=false;
    for(size_t i=0;i<3;++i)for(size_t j=0;j<3;++j)
        if(grid::edgeContact(proof.at(0),i,proof.at(1),j)==grid::Contact::Certified)certified=true;
    check(certified);
}

int main(int argc,char** argv){
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);applyEditorTheme(app);
    QTemporaryDir temp;
    check(temp.isValid());
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    oblique();
    auto scene=sample::makeScene();
    MainWindow window(scene);
    window.resize(1280,800);window.show();
    check(QTest::qWaitForWindowExposed(&window));
    auto viewport=window.findChild<Viewport*>();
    check(viewport&&viewport->ready());
    if(argc==2){
        check(window.switchProject(QString::fromLocal8Bit(argv[1])));
        QTest::qWait(600);
        check(window.grab().save("Patio-CON2.png"));
    }
    auto count=scene.entities().size();
    auto supports=scene.space.supports.size();
    auto action=[&](QString label){
        for(auto a:window.findChildren<QAction*>())if(a->text()==label){a->trigger();return;}
        check(false);
    };
    viewport->setView(View::Top);
    auto click=[&](Point p){
        auto pixel=viewport->screenRing({p}).first().toPoint();
        QTest::mouseClick(viewport,Qt::LeftButton,{},pixel);
    };
    auto draw=[&](bool accept){
        action("Figuras 2D, 3D y extrusión…");
        click({-1,0,-1});
        QTimer::singleShot(150,&window,[&]{
            auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());
            check(dialog);
            auto kind=dialog->findChild<QComboBox*>("figureKind");
            auto shape=dialog->findChild<QComboBox*>("figureShape");
            auto support=dialog->findChild<QCheckBox*>("figureSupport");
            check(kind&&shape&&support);
            kind->setCurrentIndex(int(figures::Kind::Extruded));
            shape->setCurrentIndex(int(figures::Shape::Regular));
            support->setChecked(true);
            if(argc==2)check(dialog->grab().save("Inspector-CON2.png"));
            if(accept)dialog->accept();else dialog->reject();
        });
        click({1,0,1});
    };
    draw(false);
    check(scene.entities().size()==count);
    draw(true);
    check(scene.entities().size()==count+1&&scene.space.supports.size()==supports+1);
    auto id=scene.entities().back().id;
    check(scene.space.supports.back().anchor==id&&scene.space.supports.back().points.size()==24);
    action("Deshacer");
    check(scene.entities().size()==count&&scene.space.supports.size()==supports);
    action("Rehacer");
    check(scene.entity(id).building->figure->kind==figures::Kind::Extruded);
    check(scene.space.supports.back().anchor==id);
    action("Deshacer");
    QTimer::singleShot(120,&window,[&]{
        auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());
        check(dialog);
        dialog->findChild<QComboBox*>("figureShape")->setCurrentIndex(int(figures::Shape::Free));
        dialog->findChild<QPlainTextEdit*>()->setPlainText("-1 -1\n1 -1\n1 1\n-1 1");
        dialog->accept();
    });
    viewport->figureRequested({-1,0,-1},{1,0,1});
    auto freeId=scene.entities().back().id;
    auto overlayClick=[&](QString label,Point p){
        action(label);
        auto overlay=QApplication::focusWidget();
        check(overlay&&overlay->parentWidget()==viewport);
        QTimer::singleShot(100,&window,[&]{
            auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());
            check(dialog);
            if(auto op=dialog->findChild<QComboBox*>())op->setCurrentIndex(1);
            else if(auto input=qobject_cast<QInputDialog*>(dialog))input->setDoubleValue(2);
            QTimer::singleShot(100,&window,[]{
                auto preview=qobject_cast<QDialog*>(QApplication::activeModalWidget());
                check(preview&&preview->findChild<QComboBox*>("figureKind"));
                preview->accept();
            });
            dialog->accept();
        });
        QTest::mouseClick(overlay,Qt::LeftButton,{},viewport->screenRing({p}).first().toPoint());
        QCoreApplication::sendPostedEvents(nullptr,QEvent::DeferredDelete);
    };
    overlayClick("Bordes",{0,0,-1});
    check(scene.entity(freeId).building->figure->base.outline.size()==5);
    overlayClick("Vértices",{0,0,-1});
    check(scene.entity(freeId).building->figure->base.outline.size()==4);
    QTimer::singleShot(100,&window,[]{
        auto dialog=qobject_cast<QDialog*>(QApplication::activeModalWidget());
        check(dialog);
        dialog->findChild<QComboBox*>("figureKind")->setCurrentIndex(int(figures::Kind::Extruded));
        dialog->accept();
    });
    action("Editar pieza y materiales…");
    overlayClick("Caras",{0,1,0});
    check(scene.entity(freeId).building->figure->extrusion.length==2);
    return 0;
}

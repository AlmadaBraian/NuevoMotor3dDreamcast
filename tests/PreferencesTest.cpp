#include "editor/MainWindow.h"
#include "editor/Preferences.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include <QtWidgets>
#include <QTest>
#include <iostream>
using namespace en;
#define REQUIRE(v) do{if(!(v))throw std::runtime_error(#v);}while(false)

int main(int argc,char** argv)try{
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    if(argc==1){
        QTemporaryDir temp;REQUIRE(temp.isValid());
        for(auto phase:{"write","read","reset"}){
            QProcess child;
            child.setProcessChannelMode(QProcess::ForwardedChannels);
            child.start(app.applicationFilePath(),{temp.path(),phase});
            REQUIRE(child.waitForFinished(45000)&&child.exitStatus()==QProcess::NormalExit&&child.exitCode()==0);
        }
        return 0;
    }
    REQUIRE(argc==3);
    auto root=app.arguments()[1],stage=app.arguments()[2];
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,root);
    app.setProperty("conPreferences",true);applyEditorTheme(app);
    Scene scene("editor",{});MainWindow w(scene);w.show();REQUIRE(QTest::qWaitForWindowExposed(&w));
    auto magnet=w.findChild<QAction*>("attachEdges");
    auto radius=w.findChild<QSpinBox*>("magnetRadius");
    auto config=w.findChild<QAction*>("preferences");
    auto panel=w.findChild<QWidget*>("hierarchyPanel");
    auto view=w.findChild<Viewport*>();
    QPushButton b;prefs::layers(&b,view);
    auto surfaces=b.menu()->findChild<QAction*>("supports");
    REQUIRE(magnet&&radius&&config&&panel&&surfaces);
    auto change=[&](QString label){
        bool done=false;
        QTimer::singleShot(100,&w,[&]{
            auto d=w.findChild<QDialog*>("preferencesDialog");
            if(!d)return;
            if(label.isEmpty()){
                d->findChild<QCheckBox*>("leftPanel")->setChecked(false);
                done=true;
            }else for(auto button:d->findChildren<QPushButton*>())if(button->text()==label){
                button->click();done=true;break;
            }
            d->accept();
        });
        config->trigger();REQUIRE(done);
    };
    if(stage=="write"){
        magnet->setChecked(true);radius->setValue(51);surfaces->trigger();
        prefs::create(root+"/Uno");REQUIRE(w.switchProject(root+"/Uno"));
        w.findChild<QToolButton*>("tacticalToggle")->click();
        w.findChild<QDoubleSpinBox*>("tacticalSide")->setValue(.625);
        change("Usar proyecto actual");change({});
        REQUIRE(panel->isHidden());REQUIRE(w.switchProject({}));
    }else if(stage=="read"){
        REQUIRE(magnet->isChecked()&&radius->value()==51&&surfaces->isChecked()&&panel->isHidden());
        prefs::create(root+"/Dos");REQUIRE(w.switchProject(root+"/Dos"));
        REQUIRE(prefs::project(&w)["tacticalSide"]==.625);
        REQUIRE(w.switchProject(root+"/Uno"));
        REQUIRE(prefs::project(&w)["tacticalSide"]==1);
        change("Restablecer");
        REQUIRE(w.switchProject({}));
    }else{
        REQUIRE(!magnet->isChecked()&&radius->value()==10&&!surfaces->isChecked()&&!panel->isHidden());
        REQUIRE(w.switchProject(root+"/Dos")&&prefs::project(&w)["tacticalSide"]==.625);
    }
    w.close();
    std::cout<<"Preferences "<<stage.toStdString()<<" OK"<<std::endl;return 0;
}catch(const std::exception& ex){std::cerr<<ex.what()<<std::endl;return 1;}

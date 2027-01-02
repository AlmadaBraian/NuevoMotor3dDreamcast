#include "MainWindow.h"
#include "import/Gltf.h"
#include <QComboBox>
#include "Tactical.h"
#include <QToolButton>
#include <QCheckBox>
#include "Viewport.h"
#include "scene/SampleScene.h"

#include <QApplication>
#include <QMessageBox>
#include <QOpenGLContext>

#include "Style.h"

#include "Guard.h"
#include <QTemporaryDir>
#include <QSettings>
#include <QTimer>
#include <QFile>
namespace en { int crossingCheck(MainWindow&,QStringList&); int preferencesCheck(MainWindow&,Scene&,QStringList&); int persistenceCheck(MainWindow&,Scene&,QStringList&); }
int main(int argc, char** argv)
{
    QCoreApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QSurfaceFormat::setDefaultFormat(en::Viewport::surfaceFormat());
    QApplication app(argc, argv);
    const bool verify=app.arguments().contains("--verificar-persistencia-v4");
    std::unique_ptr<QTemporaryDir> settings;
    const bool crossings=app.arguments().contains("--verificar-cruces");
    const bool verifyPreferences=app.arguments().contains("--verificar-con11");
    if(verify||verifyPreferences||crossings){
        settings=std::make_unique<QTemporaryDir>();
        if(!settings->isValid())return 2;
        QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,settings->path());
    }
    app.setProperty("conPreferences",!verify);
    en::applyEditorTheme(app);
    app.setApplicationName("Enlace Nocturno Editor");
    QOpenGLContext probe;
    if (!probe.create() || probe.format().version() < qMakePair(3, 3)) {
        QMessageBox::critical(nullptr, app.applicationName(),
                              "El viewport requiere OpenGL 3.3 o superior. Revisá el controlador de video.");
        return 1;
    }
    const bool modelDemo=app.arguments().contains("--demo-3d");
    const bool freeDemo=modelDemo||app.arguments().contains("--demo-libre")||app.arguments().contains("--demo-integrada");
    const bool demo=freeDemo||app.arguments().contains("--demo-tactica");
    auto scene = modelDemo?en::interiorDemo():demo?en::tacticalDemo():en::sample::makeScene();
    en::MainWindow window(scene);
    if(verify||verifyPreferences||crossings){
        window.resize(1440,820);
        QTimer::singleShot(500,&window,[&]{
            QStringList log;
            int result=1;
            try{result=crossings?en::crossingCheck(window,log):verifyPreferences?en::preferencesCheck(window,scene,log):en::persistenceCheck(window,scene,log);}
            catch(const std::exception& e){log<<QString::fromUtf8(e.what());}
            QFile report(crossings?"verificacion-cruces.txt":verifyPreferences?"verificacion-con11.txt":"verificacion-v4.txt");
            if(report.open(QIODevice::WriteOnly|QIODevice::NewOnly))report.write(log.join("\n").toUtf8());
            app.exit(result);
        });
    }
    window.show();
    if(demo){
        window.findChild<QToolButton*>("tacticalToggle")->click();
        window.findChild<QCheckBox*>(freeDemo?"freeMode":"motionPlay")->setChecked(true);
        auto view=window.findChild<en::Viewport*>();
        if(modelDemo){
            view->gameSettings.inputs.director.minimum=.2;
            view->gameSettings.inputs[1].step=90;
            view->gameSettings.inputs[1].smooth=true;
            try{
                auto file=QCoreApplication::applicationDirPath()+"/Vigia.glb";
                auto model=std::make_shared<en::StaticModel>(en::readGltf(file,en::sample::catalog));
                view->registerModel("Vigía",model);
                auto list=window.findChild<QComboBox*>("characterModel");
                list->setCurrentIndex(list->count()-1);
            }catch(const std::exception& e){
                QMessageBox::warning(&window,"Modelo de demostración",QString::fromUtf8(e.what()));
            }
        }
        en::frameTacticalDemo(*view);
        if(!freeDemo)view->tactical->run();
    }
    return app.exec();
}

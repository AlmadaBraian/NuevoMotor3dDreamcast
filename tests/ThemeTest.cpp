#include "editor/MainWindow.h"
#include "editor/Tactical.h"
#include "editor/Viewport.h"
#include "editor/Style.h"
#include <QtWidgets>
#include <QTest>

using namespace en;
int main(int argc,char** argv){
    QSurfaceFormat::setDefaultFormat(Viewport::surfaceFormat());
    QApplication app(argc,argv);
    applyEditorTheme(app);
    QTemporaryDir temp;
    QSettings::setPath(QSettings::IniFormat,QSettings::UserScope,temp.path());
    auto scene=tacticalDemo();
    MainWindow w(scene);
    w.resize(1500,850);
    w.show();
    if(!QTest::qWaitForWindowExposed(&w))return 1;
    auto header=w.findChild<QWidget*>("viewHeader");
    auto camera=w.findChild<QPushButton*>("gameSettings");
    auto dark=[](QWidget* widget,QPalette::ColorRole bg,QPalette::ColorRole fg){
        for(auto group:{QPalette::Active,QPalette::Inactive,QPalette::Disabled}){
            auto p=widget->palette();
            if(p.color(group,fg).lightness()-p.color(group,bg).lightness()<85)return false;
        }
        return true;
    };
    if(!dark(camera,QPalette::Button,QPalette::ButtonText)||!header->grab().save("barra.png"))return 2;
    bool ok=false;
    QTimer::singleShot(250,&w,[&]{
        auto d=qobject_cast<QDialog*>(app.activeModalWidget());
        if(!d)return;
        auto box=d->findChild<QDialogButtonBox*>();
        auto label=[&](auto b){return box->button(b)->text().remove('&');};
        qInfo()<<label(QDialogButtonBox::Ok)<<label(QDialogButtonBox::Cancel);
        ok=d->grab().save("camara.png")&&label(QDialogButtonBox::Ok)=="Aceptar"&&
            label(QDialogButtonBox::Cancel)=="Cancelar"&&
            dark(d->findChild<QTabWidget*>(),QPalette::Window,QPalette::WindowText);
        d->reject();
    });
    camera->click();
    if(!ok)return 3;
    w.findChild<QToolButton*>("tacticalToggle")->click();
    auto panel=w.findChild<QScrollArea*>("tacticalPanel");
    panel->findChild<QPushButton*>("tacticalRun")->click();
    for(auto b:panel->findChildren<QPushButton*>())
        if(b->text()=="Perfil y reglas de paso")b->click();
    QTest::qWait(200);
    auto list=panel->findChild<QListWidget*>();
    if(!list||!list->isVisible()||list->count()!=3)return 4;
    list->setCurrentRow(1);
    panel->ensureWidgetVisible(list,0,150);
    QTest::qWait(150);
    if(!panel->grab().save("superficies.png")||!dark(list,QPalette::Base,QPalette::Text)||
       !dark(list,QPalette::Highlight,QPalette::HighlightedText))return 5;
    panel->findChild<QCheckBox*>("motionJoin")->click();
    if(list->isEnabled()||!dark(list,QPalette::Base,QPalette::Text))return 6;
    QInputDialog input;
    input.setComboBoxItems({"Uno","Dos"});
    input.show();QTest::qWait(100);
    if(!dark(input.findChild<QComboBox*>(),QPalette::Base,QPalette::Text))return 7;
    return 0;
}

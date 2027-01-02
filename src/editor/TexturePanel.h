#pragma once
#include "scene/Mapping.h"
#include <QtWidgets>
namespace en {
using Paint=mapping::Application;
class TexturePanel final:public QDockWidget {
    QSettings settings{QSettings::IniFormat,QSettings::UserScope,"EnlaceNocturno","Textures3"};
    QWidget* view;
    QListWidget* list;
    QLabel *preview,*info;
    QComboBox *folders,*filter;
    QLineEdit* query;
    QToolButton *brush,*picker;
    QTimer watch;
    QStringList imports,roots,favorites,recent;
    QHash<QString,QListWidgetItem*> index;
    QHash<QString,QString> stamps;
    QString current;
    std::map<QString,std::weak_ptr<const mapping::Surface>> reused;
    bool busy=false,pending=false,recursive=true,automatic=true,monitor=true;
    QSlider* slider=nullptr;
    int errors=0;
    void refresh();
    void search();
    Paint readPaint(QString);
    bool activate(QString);
    bool eventFilter(QObject*,QEvent*)override;
public:
    ~TexturePanel() override{for(auto worker:findChildren<QThread*>()){worker->requestInterruption();worker->wait();}}
    TexturePanel(QMainWindow*,QWidget*);
    void reloadPreferences(bool startup=false);
    void updateIndex(){refresh();}
    QWidget* browser(QWidget*,std::function<void(Paint)>);
    bool matches(const QString& path,QString needle,QString root,int mode)const;
    Paint choose(QWidget*);
    void includeFiles(const QStringList&);
    Paint active;
    std::function<void(QPointF,bool)> paint;
    std::function<void()> apply;
    void collect(Paint);
    void seed(Entity&)const;
    static TexturePanel* get(QWidget*);
};
}

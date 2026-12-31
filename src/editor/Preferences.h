#pragma once
#include <QJsonObject>
class QWidget;
class QPushButton;
namespace en {
class MainWindow;
class Viewport;
struct Store;
namespace prefs {
void install(MainWindow&,Viewport&,Store&);
void create(QString path);
void load(MainWindow&,Store&);
void apply(QWidget*,const QJsonObject&);
QJsonObject project(QWidget*);
void layers(QPushButton*,Viewport*);
bool layer(QWidget*,const char*);
QString folder(QString key);
void remember(QString key,QString file);
}
}

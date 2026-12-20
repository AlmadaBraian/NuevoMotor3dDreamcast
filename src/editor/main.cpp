#include "MainWindow.h"
#include "Viewport.h"
#include "scene/SampleScene.h"

#include <QApplication>
#include <QMessageBox>
#include <QOpenGLContext>

#include "Style.h"

int main(int argc, char** argv)
{
    QCoreApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QSurfaceFormat::setDefaultFormat(en::Viewport::surfaceFormat());
    QApplication app(argc, argv);
    app.setStyleSheet(applicationStyle);
    app.setApplicationName("Enlace Nocturno Editor");
    QOpenGLContext probe;
    if (!probe.create() || probe.format().version() < qMakePair(3, 3)) {
        QMessageBox::critical(nullptr, app.applicationName(),
                              "El viewport requiere OpenGL 3.3 o superior. Revisá el controlador de video.");
        return 1;
    }
    auto scene = en::sample::makeScene();
    en::MainWindow window(scene);
    window.show();
    return app.exec();
}

#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MainWindow w;
    w.setWindowTitle("Выпуклая оболочка");
    w.resize(800, 600);
    w.show();

    return app.exec();
}

// main.cpp
#include <QApplication>
#include "Headers/mainwindow.h"

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}

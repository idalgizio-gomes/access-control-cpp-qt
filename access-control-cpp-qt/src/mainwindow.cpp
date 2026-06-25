#include "Headers/mainwindow.h"
#include "Headers/simulationtab.h"
#include <QTabWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui_(nullptr), simTab_(nullptr)
{
    auto *tabs = new QTabWidget(this);
    simTab_ = new SimulationTab(this);
    tabs->addTab(simTab_, "Simulação");
    setCentralWidget(tabs);
    setWindowTitle("Sistema de Controlo - Simulação");
}

MainWindow::~MainWindow() {}

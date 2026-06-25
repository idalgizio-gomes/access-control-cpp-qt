#pragma once
#include <QMainWindow>

namespace Ui { class MainWindow; }

class SimulationTab;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui_; // kept for potential future UI file
    SimulationTab *simTab_;
};

#pragma once
#include <QWidget>
#include <memory>

namespace controlo {
    class GestorDeAcesso;
    class SensorPessoa;
    class SensorVeiculo;
    class SemaforoVeiculos;
    class SemaforoPessoas;
}

class QPlainTextEdit;
class QPushButton;
class QLabel;
class QLineEdit;
class QComboBox;
class QTimer;

class SimulationTab : public QWidget {
    Q_OBJECT
public:
    explicit SimulationTab(QWidget *parent = nullptr);
    ~SimulationTab();

private slots:
    void iniciarSimulacao();
    void pararSimulacao();
    void passoSimulacao();
    void simularPessoa();
    void simularVeiculo();
    void aoTick();
    void acrescentarLog(const QString &texto);

private:
    std::shared_ptr<controlo::GestorDeAcesso> gestor_;
    std::shared_ptr<controlo::SensorPessoa> sensorPessoa_;
    std::shared_ptr<controlo::SensorVeiculo> sensorVeiculo_;
    std::shared_ptr<controlo::SemaforoVeiculos> semV_;
    std::shared_ptr<controlo::SemaforoPessoas> semP_;

    QPlainTextEdit *visorLog_;
    QPushButton *btnIniciar_;
    QPushButton *btnParar_;
    QPushButton *btnPasso_;
    QPushButton *btnSimularPessoa_;
    QPushButton *btnSimularVeiculo_;
    QLineEdit *editIdPessoa_;
    QLineEdit *editPlacaVeiculo_;
    QComboBox *comboTipoVeiculo_;
    QLabel *lblSV_;
    QLabel *lblSP_;
    QTimer *temporizador_;
    int contagemTicks_;
};

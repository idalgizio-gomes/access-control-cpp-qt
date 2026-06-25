#include "Headers/simulationtab.h"
#include "Headers/GestorDeAcesso.h"
#include "Headers/Sensor.h"
#include "Headers/Semaforo.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QTimer>
#include <QMetaObject>
#include <QString>

using namespace controlo;

SimulationTab::SimulationTab(QWidget *parent)
    : QWidget(parent), contagemTicks_(0)
{
    // Backend objects
    gestor_ = std::make_shared<GestorDeAcesso>();
    sensorPessoa_ = std::make_shared<SensorPessoa>();
    sensorVeiculo_ = std::make_shared<SensorVeiculo>();
    semV_ = std::make_shared<SemaforoVeiculos>("SV1");
    semP_ = std::make_shared<SemaforoPessoas>("SP1");
    gestor_->ligarSemaforos(semV_, semP_);
    sensorPessoa_->registarObserver(gestor_.get());
    sensorVeiculo_->registarObserver(gestor_.get());

    // UI
    auto *mainLay = new QVBoxLayout(this);
    auto *ctlLay = new QHBoxLayout();

    btnIniciar_ = new QPushButton("Iniciar");
    btnParar_ = new QPushButton("Parar");
    btnPasso_ = new QPushButton("Passo");
    ctlLay->addWidget(btnIniciar_);
    ctlLay->addWidget(btnParar_);
    ctlLay->addWidget(btnPasso_);

    auto *personLay = new QHBoxLayout();
    editIdPessoa_ = new QLineEdit("P-001");
    btnSimularPessoa_ = new QPushButton("Simular Pessoa");
    personLay->addWidget(new QLabel("ID Pessoa:"));
    personLay->addWidget(editIdPessoa_);
    personLay->addWidget(btnSimularPessoa_);

    auto *vehicleLay = new QHBoxLayout();
    editPlacaVeiculo_ = new QLineEdit("ABC-0001");
    comboTipoVeiculo_ = new QComboBox();
    comboTipoVeiculo_->addItems({"Ligeiro", "Pesado", "Emergência"});
    btnSimularVeiculo_ = new QPushButton("Simular Veículo");
    vehicleLay->addWidget(new QLabel("Matrícula:"));
    vehicleLay->addWidget(editPlacaVeiculo_);
    vehicleLay->addWidget(new QLabel("Tipo:"));
    vehicleLay->addWidget(comboTipoVeiculo_);
    vehicleLay->addWidget(btnSimularVeiculo_);

    lblSV_ = new QLabel("Semáforo Veículos: -");
    lblSP_ = new QLabel("Semáforo Pessoas: -");

    visorLog_ = new QPlainTextEdit();
    visorLog_->setReadOnly(true);

    mainLay->addLayout(ctlLay);
    mainLay->addLayout(personLay);
    mainLay->addLayout(vehicleLay);
    mainLay->addWidget(lblSV_);
    mainLay->addWidget(lblSP_);
    mainLay->addWidget(visorLog_);

    temporizador_ = new QTimer(this);
    temporizador_->setInterval(1000);

    connect(btnIniciar_, &QPushButton::clicked, this, &SimulationTab::iniciarSimulacao);
    connect(btnParar_, &QPushButton::clicked, this, &SimulationTab::pararSimulacao);
    connect(btnPasso_, &QPushButton::clicked, this, &SimulationTab::passoSimulacao);
    connect(btnSimularPessoa_, &QPushButton::clicked, this, &SimulationTab::simularPessoa);
    connect(btnSimularVeiculo_, &QPushButton::clicked, this, &SimulationTab::simularVeiculo);
    connect(temporizador_, &QTimer::timeout, this, &SimulationTab::aoTick);

    // Hook gestor logging to UI (thread-safe via queued invoke)
    gestor_->setLogCallback([this](const std::string &s){
        QMetaObject::invokeMethod(this, "acrescentarLog", Qt::QueuedConnection, Q_ARG(QString, QString::fromStdString(s)));
    });

    lblSV_->setText(QString::fromStdString("Semáforo Veículos: " + semV_->estadoAtual()));
    lblSP_->setText(QString::fromStdString("Semáforo Pessoas: " + semP_->estadoAtual()));
}

SimulationTab::~SimulationTab() {}

void SimulationTab::iniciarSimulacao() { temporizador_->start(); acrescentarLog("Simulação iniciada"); }
void SimulationTab::pararSimulacao() { temporizador_->stop(); acrescentarLog("Simulação parada"); }
void SimulationTab::passoSimulacao() { aoTick(); }

void SimulationTab::simularPessoa() {
    auto id = editIdPessoa_->text().toStdString();
    try {
        sensorPessoa_->simularDeteccao(id);
        acrescentarLog(QString::fromStdString("Deteção pessoa: " + id));
    } catch (...) {
        acrescentarLog("Erro ao simular pessoa");
    }
}

void SimulationTab::simularVeiculo() {
    auto placa = editPlacaVeiculo_->text().toStdString();
    auto tipo = comboTipoVeiculo_->currentText().toStdString();
    try {
        sensorVeiculo_->simularDeteccao(placa, tipo);
        acrescentarLog(QString::fromStdString("Deteção veículo: " + placa + " (" + tipo + ")"));
    } catch (...) {
        acrescentarLog("Erro ao simular veículo");
    }
}

void SimulationTab::aoTick() {
    // Avança semáforos
    semV_->atualizar();
    semP_->atualizar();
    contagemTicks_++;
    lblSV_->setText(QString::fromStdString("Semáforo Veículos: " + semV_->estadoAtual()));
    lblSP_->setText(QString::fromStdString("Semáforo Pessoas: " + semP_->estadoAtual()));

}

void SimulationTab::acrescentarLog(const QString &texto) {
    visorLog_->appendPlainText(texto);
}



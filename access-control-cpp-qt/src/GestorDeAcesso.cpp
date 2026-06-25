// GestorDeAcesso.cpp
#include "GestorDeAcesso.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <thread>
#include <chrono>
#include <atomic>

namespace controlo {

GestorDeAcesso::GestorDeAcesso() {}
GestorDeAcesso::~GestorDeAcesso() {}

void GestorDeAcesso::ligarSemaforos(std::shared_ptr<SemaforoVeiculos> sv, std::shared_ptr<SemaforoPessoas> sp) {
    semaforoVeiculos_ = sv;
    semaforoPessoas_ = sp;
}

void GestorDeAcesso::notificarSensorPessoa(const std::string &id) {
    if (id.empty()) throw ErroValidacao("ID pessoa vazio");

    Registo r;
    r.tipo = "Pessoa";
    r.id = id;
    r.detalhe = "Peão";
    r.dataHora = std::chrono::system_clock::now();
    registo_.adicionar(r);

    // Pedido de prioridade de Pessoas: abre imediatamente para pessoas durante 5s
    requestPrioridade(Prioridade::Pessoa, 0, 5);
}

void GestorDeAcesso::notificarSensorVeiculo(const std::string &matricula, const std::string &tipo) {
    if (matricula.empty()) throw ErroValidacao("Matrícula vazia");

    Registo r;
    r.tipo = "Veículo";
    r.id = matricula;
    r.detalhe = tipo;
    r.dataHora = std::chrono::system_clock::now();
    registo_.adicionar(r);

    if (tipo == "Emergência") {
        // Emergência abre imediatamente por 5s
        requestPrioridade(Prioridade::Emergencia, 0, 5);
    } else {
        // Ligeiro/Pesado: abre para veículos depois de 5s por 5s
        requestPrioridade(Prioridade::Veiculo, 5, 5);
    }
}

const RegistoAcesso& GestorDeAcesso::obterRegisto() const { return registo_; }

void GestorDeAcesso::restaurarPorDefeito() {
    // Estado por defeito: veículos abertos (verde), peões fechados (vermelho)
    if (semaforoVeiculos_) semaforoVeiculos_->definirEstado(criarEstadoVerde());
    if (semaforoPessoas_) semaforoPessoas_->definirEstado(criarEstadoVermelho());
}

void GestorDeAcesso::requestPrioridade(Prioridade p, int delayAntesAbrirSegundos, int duracaoAbrirSegundos) {
    unsigned int mySeq;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        // Se já há prioridade mais alta activa, ignora pedidos de menor prioridade
        if (p < prioridadeActiva_) return;
        seq_++;
        mySeq = seq_;
    }

    std::thread([this, p, delayAntesAbrirSegundos, duracaoAbrirSegundos, mySeq]() {
        // espera antes de abrir
        if (delayAntesAbrirSegundos > 0) std::this_thread::sleep_for(std::chrono::seconds(delayAntesAbrirSegundos));

        // verifica se foi cancelado/ultrapassado
        {
            std::lock_guard<std::mutex> lk(mtx_);
            if (mySeq != seq_) return; // pedido obsoleto
            // Só aceita se semaforos ainda existem
            prioridadeActiva_ = p;
        }

        // log: início do pedido
        if (logCallback_) {
            std::string label;
            if (p == Prioridade::Pessoa) label = "Iniciado: Pessoa — " + std::to_string(duracaoAbrirSegundos) + "s";
            else if (p == Prioridade::Emergencia) label = "Iniciado: Emergência — " + std::to_string(duracaoAbrirSegundos) + "s";
            else label = "Iniciado: Veículos — " + std::to_string(duracaoAbrirSegundos) + "s";
            logCallback_(label);
        }

        // abrir conforme prioridade
        if (p == Prioridade::Emergencia || p == Prioridade::Veiculo) {
            if (semaforoPessoas_) semaforoPessoas_->definirEstado(criarEstadoVermelho());
            if (semaforoVeiculos_) semaforoVeiculos_->definirEstado(criarEstadoVerde());
        } else if (p == Prioridade::Pessoa) {
            if (semaforoVeiculos_) semaforoVeiculos_->definirEstado(criarEstadoVermelho());
            if (semaforoPessoas_) semaforoPessoas_->definirEstado(criarEstadoVerde());
        }

        // duração do período aberto
        if (duracaoAbrirSegundos > 0) std::this_thread::sleep_for(std::chrono::seconds(duracaoAbrirSegundos));

        // ao terminar, somente procede se nenhum pedido novo tiver sobrescrito
        {
            std::lock_guard<std::mutex> lk(mtx_);
            if (mySeq != seq_) return; // outro pedido já foi aceite
            prioridadeActiva_ = Prioridade::Nenhuma;
        }

        // log: término do pedido
        if (logCallback_) {
            std::string label;
            if (p == Prioridade::Pessoa) label = "Terminado: Pessoa";
            else if (p == Prioridade::Emergencia) label = "Terminado: Emergência";
            else label = "Terminado: Veículos";
            logCallback_(label);
        }

        // Comportamento ao terminar do período:
        if (p == Prioridade::Pessoa) {
            // Depois de período de pessoa, abrir veículos durante 5s, depois fechar veículos
            requestPrioridade(Prioridade::Veiculo, 0, 5);
        } else if (p == Prioridade::Emergencia || p == Prioridade::Veiculo) {
            // Quando o período de veículos terminar, fechar veículos (colocar ambos em Vermelho)
            if (semaforoVeiculos_) semaforoVeiculos_->definirEstado(criarEstadoVermelho());
            if (semaforoPessoas_) semaforoPessoas_->definirEstado(criarEstadoVermelho());
        }
    }).detach();
}


} // namespace controlo

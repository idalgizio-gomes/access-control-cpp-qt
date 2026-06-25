// GestorDeAcesso.h
#pragma once
#include "Sensor.h"
#include "Semaforo.h"
#include "Veiculo.h"
#include "Pessoa.h"
#include "Excecoes.h"
#include <vector>
#include <string>
#include <chrono>
#include <memory>
#include <mutex>
#include <functional>

namespace controlo {

struct Registo {
    std::string tipo; // "Veiculo" ou "Pessoa"
    std::string id;   // matricula ou id pessoa
    std::string detalhe; // tipo de veiculo ou tipo de pessoa
    std::chrono::system_clock::time_point dataHora;
};

class RegistoAcesso {
public:
    void adicionar(const Registo &r);
    const std::vector<Registo>& obterRegistos() const;
    std::string paraJson() const; // simulação
    void carregarDeJson(const std::string &json); // simulação

private:
    std::vector<Registo> registos_;
};

#include <mutex>

class GestorDeAcesso : public SensorObserver {
public:
    GestorDeAcesso();
    ~GestorDeAcesso();

    void ligarSemaforos(std::shared_ptr<SemaforoVeiculos> sv, std::shared_ptr<SemaforoPessoas> sp);

    // Implementa observer
    void notificarSensorPessoa(const std::string &id) override;
    void notificarSensorVeiculo(const std::string &matricula, const std::string &tipo) override;

    const RegistoAcesso& obterRegisto() const;

private:
    enum class Prioridade { Nenhuma = 0, Veiculo = 1, Pessoa = 2, Emergencia = 3 };

    void requestPrioridade(Prioridade p, int delayAntesAbrirSegundos, int duracaoAbrirSegundos);
    void restaurarPorDefeito();

    std::shared_ptr<SemaforoVeiculos> semaforoVeiculos_;
    std::shared_ptr<SemaforoPessoas> semaforoPessoas_;
    RegistoAcesso registo_;

    std::mutex mtx_;
    Prioridade prioridadeActiva_ = Prioridade::Nenhuma;
    unsigned int seq_ = 0; // sequence for cancellation

    // Logging callback (informal events)
    std::function<void(const std::string&)> logCallback_;
public:
    void setLogCallback(std::function<void(const std::string&)> cb) { logCallback_ = std::move(cb); }
};

} // namespace controlo

// Semaforo.h
#pragma once
#include <memory>
#include <string>
#include <chrono>
#include <functional>

namespace controlo {

class Semaforo;

class EstadoSemaforo {
public:
    virtual ~EstadoSemaforo() {}
    virtual void entrar(Semaforo &s) = 0;
    virtual void sair(Semaforo &s) = 0;
    virtual std::string nome() const = 0;
};

class Semaforo {
public:
    Semaforo(const std::string &id);
    ~Semaforo();

    void definirEstado(std::unique_ptr<EstadoSemaforo> e);
    void atualizar();
    std::string estadoAtual() const;
    const std::string& id() const;

    // Permite agendar ações (ex: bloquear durante X segundos)
    void agendarBloqueio(std::chrono::seconds duracao);

private:
    std::unique_ptr<EstadoSemaforo> estado_;
    std::string id_;
    std::chrono::time_point<std::chrono::steady_clock> bloqueioFim_;
    bool estaBloqueado() const;
};

// Estados concretos
std::unique_ptr<EstadoSemaforo> criarEstadoVerde();
std::unique_ptr<EstadoSemaforo> criarEstadoAmarelo();
std::unique_ptr<EstadoSemaforo> criarEstadoVermelho();
std::unique_ptr<EstadoSemaforo> criarEstadoManutencao();

class SemaforoVeiculos : public Semaforo {
public:
    using Semaforo::Semaforo;
};

class SemaforoPessoas : public Semaforo {
public:
    using Semaforo::Semaforo;
};

} // namespace controlo

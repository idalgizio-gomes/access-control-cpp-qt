// Semaforo.cpp
#include "Semaforo.h"
#include <iostream>

namespace controlo {

// Estados concretos
class EstadoVerde : public EstadoSemaforo {
public:
    void entrar(Semaforo &s) override { /* lógica ao entrar em verde */ }
    void sair(Semaforo &s) override { }
    std::string nome() const override { return "Verde"; }
};

class EstadoAmarelo : public EstadoSemaforo {
public:
    void entrar(Semaforo &s) override { }
    void sair(Semaforo &s) override { }
    std::string nome() const override { return "Amarelo"; }
};

class EstadoVermelho : public EstadoSemaforo {
public:
    void entrar(Semaforo &s) override { }
    void sair(Semaforo &s) override { }
    std::string nome() const override { return "Vermelho"; }
};

class EstadoManutencao : public EstadoSemaforo {
public:
    void entrar(Semaforo &s) override { }
    void sair(Semaforo &s) override { }
    std::string nome() const override { return "Manutencao"; }
};

Semaforo::Semaforo(const std::string &id)
    : estado_(criarEstadoVermelho()), id_(id), bloqueioFim_() {}

Semaforo::~Semaforo() {}

void Semaforo::definirEstado(std::unique_ptr<EstadoSemaforo> e) {
    if (e) {
        if (estado_) estado_->sair(*this);
        estado_ = std::move(e);
        if (estado_) estado_->entrar(*this);
    }
}

void Semaforo::atualizar() {
    // verifica bloqueio
    if (estaBloqueado()) {
        // força vermelho durante bloqueio
        if (estado_ && estado_->nome() != "Vermelho") {
            definirEstado(criarEstadoVermelho());
        }
    }
}

std::string Semaforo::estadoAtual() const {
    return estado_ ? estado_->nome() : "Desconhecido";
}

const std::string& Semaforo::id() const { return id_; }

void Semaforo::agendarBloqueio(std::chrono::seconds duracao) {
    bloqueioFim_ = std::chrono::steady_clock::now() + duracao;
}

bool Semaforo::estaBloqueado() const {
    if (bloqueioFim_.time_since_epoch().count() == 0) return false;
    return std::chrono::steady_clock::now() < bloqueioFim_;
}

std::unique_ptr<EstadoSemaforo> criarEstadoVerde() { return std::unique_ptr<EstadoSemaforo>(new EstadoVerde()); }
std::unique_ptr<EstadoSemaforo> criarEstadoAmarelo() { return std::unique_ptr<EstadoSemaforo>(new EstadoAmarelo()); }
std::unique_ptr<EstadoSemaforo> criarEstadoVermelho() { return std::unique_ptr<EstadoSemaforo>(new EstadoVermelho()); }
std::unique_ptr<EstadoSemaforo> criarEstadoManutencao() { return std::unique_ptr<EstadoSemaforo>(new EstadoManutencao()); }

} // namespace controlo

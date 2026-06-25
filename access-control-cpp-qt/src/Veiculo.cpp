// Veiculo.cpp
#include "Veiculo.h"

namespace controlo {

Veiculo::Veiculo(const std::string &matricula, const std::string &marca)
    : matricula_(matricula), marca_(marca) {}

Veiculo::~Veiculo() {}

const std::string& Veiculo::obterMatricula() const { return matricula_; }
const std::string& Veiculo::obterMarca() const { return marca_; }

std::ostream& operator<<(std::ostream &os, const Veiculo &v) {
    os << "[" << v.tipo() << "] " << v.matricula_ << " (" << v.marca_ << ")";
    return os;
}

std::string Ligeiro::tipo() const { return "Ligeiro"; }
std::string Pesado::tipo() const { return "Pesado"; }
std::string Emergencia::tipo() const { return "Emergencia"; }

} // namespace controlo

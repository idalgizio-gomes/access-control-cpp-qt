// Pessoa.cpp
#include "Pessoa.h"

namespace controlo {

Pessoa::Pessoa(const std::string &nome, const std::string &id) : nome_(nome), id_(id) {}
Pessoa::~Pessoa() {}

const std::string& Pessoa::obterNome() const { return nome_; }
const std::string& Pessoa::obterId() const { return id_; }

std::ostream& operator<<(std::ostream &os, const Pessoa &p) {
    os << "[" << p.tipo() << "] " << p.nome_ << " (" << p.id_ << ")";
    return os;
}

std::string Visitante::tipo() const { return "Visitante"; }
std::string Colaborador::tipo() const { return "Colaborador"; }
std::string Fornecedor::tipo() const { return "Fornecedor"; }

} // namespace controlo

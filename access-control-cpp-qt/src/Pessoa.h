// Pessoa.h
#pragma once
#include <string>
#include <iostream>

namespace controlo {

class Pessoa {
public:
    Pessoa(const std::string &nome, const std::string &id);
    virtual ~Pessoa();

    const std::string& obterNome() const;
    const std::string& obterId() const;

    virtual std::string tipo() const = 0;

    friend std::ostream& operator<<(std::ostream &os, const Pessoa &p);

protected:
    std::string nome_;
    std::string id_;
};

class Visitante : public Pessoa {
public:
    using Pessoa::Pessoa;
    std::string tipo() const override;
};

class Colaborador : public Pessoa {
public:
    using Pessoa::Pessoa;
    std::string tipo() const override;
};

class Fornecedor : public Pessoa {
public:
    using Pessoa::Pessoa;
    std::string tipo() const override;
};

} // namespace controlo

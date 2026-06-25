// Veiculo.h
#pragma once
#include <string>
#include <iostream>

namespace controlo {

class Veiculo {
public:
    Veiculo(const std::string &matricula, const std::string &marca);
    virtual ~Veiculo();

    const std::string& obterMatricula() const;
    const std::string& obterMarca() const;

    virtual std::string tipo() const = 0; // método puro

    // Overload operador << para debug
    friend std::ostream& operator<<(std::ostream &os, const Veiculo &v);

protected:
    std::string matricula_;
    std::string marca_;
};

class Ligeiro : public Veiculo {
public:
    using Veiculo::Veiculo;
    std::string tipo() const override;
};

class Pesado : public Veiculo {
public:
    using Veiculo::Veiculo;
    std::string tipo() const override;
};

class Emergencia : public Veiculo {
public:
    using Veiculo::Veiculo;
    std::string tipo() const override;
};

} // namespace controlo

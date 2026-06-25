// Excecoes.h
#pragma once
#include <stdexcept>
#include <string>

namespace controlo {

class ErroValidacao : public std::runtime_error {
public:
    explicit ErroValidacao(const std::string &msg) : std::runtime_error(msg) {}
};

class ErroPersistencia : public std::runtime_error {
public:
    explicit ErroPersistencia(const std::string &msg) : std::runtime_error(msg) {}
};

} // namespace controlo

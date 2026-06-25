// RegistoAcesso.cpp
#include "GestorDeAcesso.h"
#include <sstream>
#include <iomanip>
#include <ctime>

namespace controlo {

void RegistoAcesso::adicionar(const Registo &r) {
    registos_.push_back(r);
}

const std::vector<Registo>& RegistoAcesso::obterRegistos() const { return registos_; }

std::string RegistoAcesso::paraJson() const {
    std::ostringstream oss;
    oss << "[\n";
    bool first = true;
    for (const auto &r : registos_) {
        if (!first) oss << ",\n";
        first = false;
        std::time_t t = std::chrono::system_clock::to_time_t(r.dataHora);
        oss << "  {\"tipo\": \"" << r.tipo << "\", \"id\": \"" << r.id << "\", \"detalhe\": \"" << r.detalhe << "\", \"dataHora\": \"" << std::put_time(std::localtime(&t), "%Y-%m-%d %H:%M:%S") << "\"}";
    }
    oss << "\n]";
    return oss.str();
}

void RegistoAcesso::carregarDeJson(const std::string &json) {
    (void)json; // stub
}

} // namespace controlo

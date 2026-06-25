// Sensor.cpp
#include "Sensor.h"
#include <algorithm>

namespace controlo {

void Sensor::registarObserver(SensorObserver *obs) {
    if (!obs) return;
    observers_.push_back(obs);
}

void Sensor::removerObserver(SensorObserver *obs) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), obs), observers_.end());
}

void Sensor::notificarPessoa(const std::string &id) {
    for (auto o : observers_) if (o) o->notificarSensorPessoa(id);
}

void Sensor::notificarVeiculo(const std::string &matricula, const std::string &tipo) {
    for (auto o : observers_) if (o) o->notificarSensorVeiculo(matricula, tipo);
}

void SensorPessoa::simularDeteccao(const std::string &id) {
    notificarPessoa(id);
}

void SensorVeiculo::simularDeteccao(const std::string &matricula, const std::string &tipo) {
    notificarVeiculo(matricula, tipo);
}

} // namespace controlo

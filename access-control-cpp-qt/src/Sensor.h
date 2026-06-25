// Sensor.h
#pragma once
#include <string>
#include <vector>
#include <memory>
#include <functional>

namespace controlo {

class SensorObserver {
public:
    virtual ~SensorObserver() {}
    virtual void notificarSensorPessoa(const std::string &id) = 0;
    virtual void notificarSensorVeiculo(const std::string &matricula, const std::string &tipo) = 0;
};

class Sensor {
public:
    virtual ~Sensor() {}
    void registarObserver(SensorObserver *obs);
    void removerObserver(SensorObserver *obs);

protected:
    void notificarPessoa(const std::string &id);
    void notificarVeiculo(const std::string &matricula, const std::string &tipo);

private:
    std::vector<SensorObserver*> observers_;
};

class SensorPessoa : public Sensor {
public:
    void simularDeteccao(const std::string &id);
};

class SensorVeiculo : public Sensor {
public:
    void simularDeteccao(const std::string &matricula, const std::string &tipo);
};

} // namespace controlo

#include "ECUManager.h"
#include "DiagnosticTool.h"
#include <iostream>

ECUManager::ECUManager() {
    std::cout << "ECUManager created" << std::endl;
}

ECUManager::~ECUManager() {
    std::cout << "ECUManager destroyed" << std::endl;
}

void ECUManager::addSensor(std::shared_ptr<ISensor> sensor) {
    m_sensors.push_back(sensor);
}

void ECUManager::shareSensorWithLogger(int sensorId, DataLoggingService& logger) {
    if (sensorId >= 0 && sensorId < m_sensors.size()) {
        logger.addSensor(m_sensors[sensorId]);
    }
}

void ECUManager::removeSensor(int sensorId) {
    if (sensorId >= 0 && sensorId < m_sensors.size()) {
        m_sensors.erase(m_sensors.begin() + sensorId);
    }
}

void ECUManager::checkAllSensors() const {
    std::cout << "ECUManager checking sensors:" << std::endl;
    for (const auto& sensor : m_sensors) {
        sensor->read();
    }
}

size_t ECUManager::sensorCount() const {
    return m_sensors.size();
}

void ECUManager::setDiagnosticTool(std::shared_ptr<DiagnosticTool> diagTool) {
    m_diagTool = diagTool;
}

std::shared_ptr<ISensor> ECUManager::getSensor(int sensorId) {
    if (sensorId >= 0 && sensorId < m_sensors.size()) {
        return m_sensors[sensorId];
    }
    return nullptr;
}

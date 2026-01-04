#include "DataLoggingService.h"
#include <iostream>

void DataLoggingService::addSensor(std::shared_ptr<ISensor> sensor) {
    m_loggedSensors.push_back(sensor);
}

void DataLoggingService::checkAllSensors() const {
    std::cout << "DataLoggingService checking sensors:" << std::endl;
    for (const auto& sensor : m_loggedSensors) {
        sensor->read();
    }
}

size_t DataLoggingService::sensorCount() const {
    return m_loggedSensors.size();
}

#include "ECUManagerPool.h"

void ECUManagerPool::addSensor(SensorPtr sensor) {
    m_sensors.push_back(std::move(sensor));
}

void ECUManagerPool::checkAllSensors() const {
    for (const auto& sensor : m_sensors) {
        sensor->read();
    }
}

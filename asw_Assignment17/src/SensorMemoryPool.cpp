#include "SensorMemoryPool.h"
#include <iostream>

// --- SensorMemoryPool ---

SensorMemoryPool::SensorMemoryPool() {
    // Initially, all sensors in the pool are free
    for (auto& sensor : m_tempSensorPool) {
        m_freeTempSensors.push_back(&sensor);
    }
    for (auto& sensor : m_speedSensorPool) {
        m_freeSpeedSensors.push_back(&sensor);
    }
    std::cout << "SensorMemoryPool created. " 
              << m_freeTempSensors.size() << " temp sensors and "
              << m_freeSpeedSensors.size() << " speed sensors available." << std::endl;
}

SensorPtr SensorMemoryPool::acquireTemperatureSensor() {
    if (m_freeTempSensors.empty()) {
        return SensorPtr(nullptr, SensorCustomDeleter(*this));
    }
    TemperatureSensor* sensor = m_freeTempSensors.back();
    m_freeTempSensors.pop_back();
    std::cout << "Acquired TemperatureSensor from pool. " << m_freeTempSensors.size() << " remaining." << std::endl;
    return SensorPtr(sensor, SensorCustomDeleter(*this));
}

SensorPtr SensorMemoryPool::acquireSpeedSensor() {
    if (m_freeSpeedSensors.empty()) {
        return SensorPtr(nullptr, SensorCustomDeleter(*this));
    }
    SpeedSensor* sensor = m_freeSpeedSensors.back();
    m_freeSpeedSensors.pop_back();
    std::cout << "Acquired SpeedSensor from pool. " << m_freeSpeedSensors.size() << " remaining." << std::endl;
    return SensorPtr(sensor, SensorCustomDeleter(*this));
}

void SensorMemoryPool::returnSensor(ISensor* sensor) {
    // Use dynamic_cast to check the actual type of the sensor
    if (auto tempSensor = dynamic_cast<TemperatureSensor*>(sensor)) {
        m_freeTempSensors.push_back(tempSensor);
        std::cout << "Returned TemperatureSensor to pool. " << m_freeTempSensors.size() << " available." << std::endl;
    } else if (auto speedSensor = dynamic_cast<SpeedSensor*>(sensor)) {
        m_freeSpeedSensors.push_back(speedSensor);
        std::cout << "Returned SpeedSensor to pool. " << m_freeSpeedSensors.size() << " available." << std::endl;
    }
}


// --- SensorCustomDeleter ---

SensorCustomDeleter::SensorCustomDeleter(SensorMemoryPool& pool) : m_pool(pool) {}

void SensorCustomDeleter::operator()(ISensor* sensor) const {
    std::cout << "Custom deleter called. Returning sensor to pool." << std::endl;
    m_pool.returnSensor(sensor);
}


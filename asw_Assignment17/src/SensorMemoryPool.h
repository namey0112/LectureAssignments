#ifndef SENSORMEMORYPOOL_H
#define SENSORMEMORYPOOL_H

#include "TemperatureSensor.h"
#include "SpeedSensor.h"
#include <array>
#include <memory>
#include <vector>
#include <functional>

constexpr size_t POOL_SIZE = 10;

// Forward declare the custom deleter
class SensorCustomDeleter;

// Type alias for the unique_ptr with the custom deleter
using SensorPtr = std::unique_ptr<ISensor, SensorCustomDeleter>;


class SensorMemoryPool {
public:
    SensorMemoryPool();

    SensorPtr acquireTemperatureSensor();
    SensorPtr acquireSpeedSensor();

    void returnSensor(ISensor* sensor);

private:
    std::array<TemperatureSensor, POOL_SIZE> m_tempSensorPool;
    std::array<SpeedSensor, POOL_SIZE> m_speedSensorPool;

    std::vector<TemperatureSensor*> m_freeTempSensors;
    std::vector<SpeedSensor*> m_freeSpeedSensors;
};

// Custom deleter
class SensorCustomDeleter {
public:
    explicit SensorCustomDeleter(SensorMemoryPool& pool);
    void operator()(ISensor* sensor) const;

private:
    SensorMemoryPool& m_pool;
};


#endif //SENSORMEMORYPOOL_H

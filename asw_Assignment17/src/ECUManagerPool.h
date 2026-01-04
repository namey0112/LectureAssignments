#ifndef ECUMANAGERPOOL_H
#define ECUMANAGERPOOL_H

#include "SensorMemoryPool.h"
#include <vector>

class ECUManagerPool {
public:
    void addSensor(SensorPtr sensor);
    void checkAllSensors() const;

private:
    std::vector<SensorPtr> m_sensors;
};

#endif //ECUMANAGERPOOL_H

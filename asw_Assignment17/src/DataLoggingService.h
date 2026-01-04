#ifndef DATALOGGINGSERVICE_H
#define DATALOGGINGSERVICE_H

#include "ISensor.h"
#include <vector>
#include <memory>

class DataLoggingService {
public:
    void addSensor(std::shared_ptr<ISensor> sensor);
    void checkAllSensors() const;
    size_t sensorCount() const;

private:
    std::vector<std::shared_ptr<ISensor>> m_loggedSensors;
};

#endif //DATALOGGINGSERVICE_H

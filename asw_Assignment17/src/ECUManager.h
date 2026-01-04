#ifndef ECUMANAGER_H
#define ECUMANAGER_H

#include "ISensor.h"
#include "DataLoggingService.h"
#include <vector>
#include <memory>

class DiagnosticTool; // Forward declaration

class ECUManager {
public:
    ECUManager();
    ~ECUManager();
    void addSensor(std::shared_ptr<ISensor> sensor);
    void shareSensorWithLogger(int sensorId, DataLoggingService& logger);
    void removeSensor(int sensorId);
    void checkAllSensors() const;
    size_t sensorCount() const;
    void setDiagnosticTool(std::shared_ptr<DiagnosticTool> diagTool);
    std::shared_ptr<ISensor> getSensor(int sensorId);


private:
    std::vector<std::shared_ptr<ISensor>> m_sensors;
    std::shared_ptr<DiagnosticTool> m_diagTool;
};

#endif //ECUMANAGER_H

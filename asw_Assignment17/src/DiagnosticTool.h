#ifndef DIAGNOSTICTOOL_H
#define DIAGNOSTICTOOL_H

#include <memory>
#include <vector>
#include "ISensor.h"

// Forward declaration to break circular dependency
class ECUManager;

class DiagnosticTool {
public:
    DiagnosticTool();
    ~DiagnosticTool();

    void setECU(std::shared_ptr<ECUManager> ecu);
    void addSensorToMonitor(std::weak_ptr<ISensor> sensor);
    void checkSensors();

private:
    // std::shared_ptr<ECUManager> m_ecu; // This will create a circular dependency
    std::weak_ptr<ECUManager> m_ecu; // This will be the fix
    std::vector<std::weak_ptr<ISensor>> m_sensorsToMonitor;
};

#endif //DIAGNOSTICTOOL_H

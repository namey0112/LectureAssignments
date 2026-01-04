#include "DiagnosticTool.h"
#include "ECUManager.h" // Include the full definition here
#include <iostream>

DiagnosticTool::DiagnosticTool() {
    std::cout << "DiagnosticTool created" << std::endl;
}

DiagnosticTool::~DiagnosticTool() {
    std::cout << "DiagnosticTool destroyed" << std::endl;
}

void DiagnosticTool::setECU(std::shared_ptr<ECUManager> ecu) {
    m_ecu = ecu;
}

void DiagnosticTool::addSensorToMonitor(std::weak_ptr<ISensor> sensor) {
    m_sensorsToMonitor.push_back(sensor);
}

void DiagnosticTool::checkSensors() {
    std::cout << "DiagnosticTool checking sensors:" << std::endl;
    for (auto& weak_sensor : m_sensorsToMonitor) {
        if (auto sensor = weak_sensor.lock()) {
            std::cout << " - Running diagnostics on sensor." << std::endl;
            sensor->runDiagnostics();
        } else {
            std::cout << " - Sensor has been disconnected." << std::endl;
        }
    }
}

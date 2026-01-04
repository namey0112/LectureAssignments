#include "SpeedSensor.h"
#include <iostream>

void SpeedSensor::read() const {
    std::cout << "Reading Speed Sensor" << std::endl;
}

void SpeedSensor::runDiagnostics() const {
    std::cout << "Running diagnostics on Speed Sensor" << std::endl;
}

#include "TemperatureSensor.h"
#include <iostream>

void TemperatureSensor::read() const {
    std::cout << "Reading Temperature Sensor" << std::endl;
}

void TemperatureSensor::runDiagnostics() const {
    std::cout << "Running diagnostics on Temperature Sensor" << std::endl;
}

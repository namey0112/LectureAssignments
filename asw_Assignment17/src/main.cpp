#include <iostream>
#include "ECUManager.h"
#include "DataLoggingService.h"
#include "DiagnosticTool.h"
#include "TemperatureSensor.h"
#include "SpeedSensor.h"
#include "ECUManagerPool.h"
#include "SensorMemoryPool.h"

void part1() {
    std::cout << "Part 1: Exclusive Sensor Ownership (std::unique_ptr)" << std::endl;
    std::cout << "Functionality moved to part 2 and beyond, and rewritten in part 4." << std::endl;
}

void part2() {
    std::cout << "\nPart 2: The Need for Shared Data (std::shared_ptr)" << std::endl;
    ECUManager ecu;
    DataLoggingService logger;

    ecu.addSensor(std::make_shared<TemperatureSensor>());
    ecu.addSensor(std::make_shared<SpeedSensor>());
    ecu.shareSensorWithLogger(0, logger);

    std::cout << "ECU has " << ecu.sensorCount() << " sensors, logger has " << logger.sensorCount() << " sensor." << std::endl;
    
    std::cout << "ECU removing sensor 0." << std::endl;
    ecu.removeSensor(0);

    std::cout << "ECU has " << ecu.sensorCount() << " sensors, logger has " << logger.sensorCount() << " sensor." << std::endl;
    logger.checkAllSensors();
}

void part3_scenario_A_and_B() {
    std::cout << "\nPart 3: Scenario A & B - Circular Dependencies and weak_ptr" << std::endl;
    
    {
        std::shared_ptr<ECUManager> ecu = std::make_shared<ECUManager>();
        std::shared_ptr<DiagnosticTool> diagTool = std::make_shared<DiagnosticTool>();

        // Create circular dependency
        ecu->setDiagnosticTool(diagTool);
        diagTool->setECU(ecu);

        std::cout << "ecu use_count: " << ecu.use_count() << std::endl;
        std::cout << "diagTool use_count: " << diagTool.use_count() << std::endl;

        std::cout << "Leaving scope. If destructors are not called, there is a memory leak." << std::endl;
        std::cout << "With weak_ptr in DiagnosticTool, destructors will be called." << std::endl;
    }
}

void part3_scenario_C() {
    std::cout << "\nPart 3: Scenario C - Observing an Object with weak_ptr" << std::endl;
    ECUManager ecu;
    DataLoggingService logger;
    DiagnosticTool diagTool;

    ecu.addSensor(std::make_shared<TemperatureSensor>());
    ecu.addSensor(std::make_shared<SpeedSensor>());

    diagTool.addSensorToMonitor(ecu.getSensor(0));
    diagTool.addSensorToMonitor(ecu.getSensor(1));

    ecu.shareSensorWithLogger(0, logger);
    
    diagTool.checkSensors();

    std::cout << "\nECU removes sensor 0." << std::endl;
    ecu.removeSensor(0);
    diagTool.checkSensors();
    
    std::cout << "\nClearing logger. Sensor 0 should now be disconnected." << std::endl;
    DataLoggingService newLogger;
    logger = newLogger;
    diagTool.checkSensors();
}

void part4() {
    std::cout << "\nPart 4: Smart Pointers and Memory Pools" << std::endl;
    SensorMemoryPool pool;
    ECUManagerPool ecuPool;

    std::cout << "\nAcquiring sensors from pool..." << std::endl;
    auto tempSensor = pool.acquireTemperatureSensor();
    auto speedSensor = pool.acquireSpeedSensor();

    ecuPool.addSensor(std::move(tempSensor));
    ecuPool.addSensor(std::move(speedSensor));

    ecuPool.checkAllSensors();

    std::cout << "\nECUManagerPool is going out of scope. Sensors will be returned to the pool." << std::endl;
}


int main() {
    part1();
    part2();
    part3_scenario_A_and_B();
    part3_scenario_C();
    part4();
    return 0;
}
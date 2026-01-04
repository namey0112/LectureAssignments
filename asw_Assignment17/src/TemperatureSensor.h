#ifndef TEMPERATURESENSOR_H
#define TEMPERATURESENSOR_H

#include "ISensor.h"

class TemperatureSensor : public ISensor {
public:
    void read() const override;
    void runDiagnostics() const override;
};

#endif //TEMPERATURESENSOR_H

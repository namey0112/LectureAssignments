#ifndef SPEEDSENSOR_H
#define SPEEDSENSOR_H

#include "ISensor.h"

class SpeedSensor : public ISensor {
public:
    void read() const override;
    void runDiagnostics() const override;
};

#endif //SPEEDSENSOR_H

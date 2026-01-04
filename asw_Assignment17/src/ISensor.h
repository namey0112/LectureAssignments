#ifndef ISENSOR_H
#define ISENSOR_H

class ISensor {
public:
    virtual ~ISensor() = default;
    virtual void read() const = 0;
    virtual void runDiagnostics() const {}
};

#endif //ISENSOR_H

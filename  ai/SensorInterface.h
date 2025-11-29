#ifndef SENSOR_INTERFACE_H
#define SENSOR_INTERFACE_H

#include <string>

class ISensor {
public:
    virtual void InitializeSensor(const std::string& type) = 0;
    virtual float ReadValue() = 0;
    virtual ~ISensor() = default;
};

#endif // SENSOR_INTERFACE_H

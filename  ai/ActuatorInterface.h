#ifndef ACTUATOR_INTERFACE_H
#define ACTUATOR_INTERFACE_H

#include <string>

class IActuator {
public:
    virtual void InitializeActuator(const std::string& type) = 0;
    virtual void ApplyAction(float value) = 0;
    virtual ~IActuator() = default;
};

#endif // ACTUATOR_INTERFACE_H

/*
Abstract class for future algoritjm
Katsyaryna Anikevich
*/
#ifndef ACTUATOR_INTERFACE_H
#define ACTUATOR_INTERFACE_H

#include <string>

class IActuator {
public:
    virtual void initializeActuator(const std::string& type) = 0;
    virtual void applyAction(float value) = 0;
    virtual ~IActuator() = default;
};

#endif // ACTUATOR_INTERFACE_H

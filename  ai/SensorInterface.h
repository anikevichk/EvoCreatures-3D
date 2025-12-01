/*
Abstract class for future algoritjm
Katsyaryna Anikevich
*/
#ifndef SENSOR_INTERFACE_H
#define SENSOR_INTERFACE_H

#include <string>

class ISensor {
public:
    virtual void initializeSensor(const std::string& type) = 0;
    virtual float readValue() = 0;
    virtual ~ISensor() = default;
};

#endif // SENSOR_INTERFACE_H

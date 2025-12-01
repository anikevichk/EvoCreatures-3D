/*
Abstract class for future algoritjm
Katsyaryna Anikevich
*/
#ifndef EVOLUTION_INTERFACE_H
#define EVOLUTION_INTERFACE_H

#include <functional>
#include "../object/BaseObject.h"

class IEvolution {
public:
    virtual void setFitnessCriteria(const std::function<float(const BaseObject&)>& fitnessFunction) = 0;
    virtual void setMutationRate(float rate) = 0;
    virtual void setCrossoverRate(float rate) = 0;
    virtual void runEvolution(int generations) = 0;
    virtual void getBestCreature() = 0;
    virtual ~IEvolution() = default;
};

#endif // EVOLUTION_INTERFACE_H

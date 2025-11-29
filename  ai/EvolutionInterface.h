#ifndef EVOLUTION_INTERFACE_H
#define EVOLUTION_INTERFACE_H

#include <functional>
#include "../object/BaseObject.h"

class IEvolution {
public:
    virtual void SetFitnessCriteria(const std::function<float(const BaseObject&)>& fitnessFunction) = 0;
    virtual void SetMutationRate(float rate) = 0;
    virtual void SetCrossoverRate(float rate) = 0;
    virtual void RunEvolution(int generations) = 0;
    virtual void GetBestCreature() = 0;
    virtual ~IEvolution() = default;
};

#endif // EVOLUTION_INTERFACE_H

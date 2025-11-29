//
// Created by mivashch on 11/27/25.
//

#ifndef RAYLIBTEST_BOXOBJECT_H
#define RAYLIBTEST_BOXOBJECT_H
#include "StaticBoxObject.h"
#include "../constants.h"

class BoxObject : public StaticBoxObject {
public:
    BoxObject(rp3d::PhysicsCommon& physicsCommon,
              rp3d::PhysicsWorld* world,
              const  rp3d::Vector3& Extents,
              float mass,
              rp3d::Vector3 startPos)
    : StaticBoxObject(physicsCommon, world, Extents, startPos),
      massKg(mass) {}

    void createObject() override;
    void applyWaterPhysics(const WaterParams &wp) override;

private:
    float massKg;
};


#endif //RAYLIBTEST_BOXOBJECT_H
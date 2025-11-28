//
// Created by mivashch on 11/27/25.
//

#ifndef RAYLIBTEST_SPHEREOBJECT_H
#define RAYLIBTEST_SPHEREOBJECT_H

#include "Object.h"


class SphereObject : public BaseObject {
public:
    SphereObject(rp3d::PhysicsCommon& physicsCommon,
                   rp3d::PhysicsWorld* world,
                   float mass,
                   float radius,
                   rp3d::Vector3 startPos):
                        BaseObject(physicsCommon, world, startPos),
                        massKg(mass), radius(radius){}
    void createObject() override;
    void reset() override;
    void applyWaterPhysics(const WaterParams &wp) override;
private:
    float massKg;
    float radius;
};


#endif //RAYLIBTEST_SPHEREOBJECT_H
//
// Created by mivashch on 11/27/25.
//

#ifndef RAYLIBTEST_SPHEREOBJECT_H
#define RAYLIBTEST_SPHEREOBJECT_H

#include "BaseObject.h"
#include <optional>


class SphereObject : public BaseObject {
public:
    SphereObject(rp3d::PhysicsCommon& physicsCommon,
               rp3d::PhysicsWorld* world,
               float mass,
               float radius,
               rp3d::Vector3 startPos,
               Color color,
               std::optional<Vector3> drawPosition = std::nullopt):
                    BaseObject(physicsCommon, world, startPos),
                    massKg(mass), radius(radius), color_(color), drawPosition_(drawPosition) {}
    void createObject() override;
    void applyWaterPhysics(const WaterParams &wp) override;
    void draw() override;
private:
    float massKg;
    float radius;
    std::optional<Vector3> drawPosition_;
    Color color_;

};


#endif //RAYLIBTEST_SPHEREOBJECT_H
/*
 *Declaration of sphere object, inherited from Base object;
 *Matvii Ivashcheko
 */

#pragma once
#include <optional>
#include "BaseObject.h"


class SphereObject : public BaseObject {
public:
    SphereObject(rp3d::PhysicsCommon& physicsCommon,
               rp3d::PhysicsWorld* world,
               float radius,
               float mass,
               rp3d::Vector3 startPos,
               Color color,
               std::optional<Vector3> drawPosition = std::nullopt):
                    BaseObject(physicsCommon, world, startPos),
                    massKg_(mass), radius_(radius), color_(color), drawPosition_(drawPosition) {}
    void createObject() override;
    void applyWaterPhysics(const WaterParams &wp) override;
    void draw() override;
private:
    float massKg_;
    float radius_;
    std::optional<Vector3> drawPosition_;
    Color color_;

};


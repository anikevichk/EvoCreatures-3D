/*
 * Declaration of static box inherited from base object
 * Matvii Ivashchenko
 */

#pragma once
#include "BaseObject.h"
#include <optional>


class StaticBoxObject: public BaseObject {
public:
    StaticBoxObject(rp3d::PhysicsCommon& physicsCommon,
                              rp3d::PhysicsWorld* world,
                              const rp3d::Vector3& Extents,
                              rp3d::Vector3 startPos, int Width, int Height, int Length, Color clr, std::optional<Vector3> drawPosition = std::nullopt)
: BaseObject(physicsCommon, world, startPos),
  halfExtents_(Extents),width_(Width),height_(Height), length_(Length), color_(clr), drawPosition_(drawPosition) {}

    void createObject() override;
    void applyWaterPhysics(const WaterParams& wp) override {};
    void draw() override;

protected:
    rp3d::Vector3 halfExtents_;
    int width_, height_, length_;
    Color color_;
    std::optional<Vector3> drawPosition_;
};



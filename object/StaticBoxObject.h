//
// Created by mivashch on 11/27/25.
//

#ifndef RAYLIBTEST_STATICBOXOBJECT_H
#define RAYLIBTEST_STATICBOXOBJECT_H
#include "BaseObject.h"
#include <optional>


class StaticBoxObject: public BaseObject {
public:
    StaticBoxObject(rp3d::PhysicsCommon& physicsCommon,
                              rp3d::PhysicsWorld* world,
                              const rp3d::Vector3& Extents,
                              rp3d::Vector3 startPos, int Width, int Height, int Length, Color clr, std::optional<Vector3> drawPosition = std::nullopt)
: BaseObject(physicsCommon, world, startPos),
  halfExtents(Extents),width_(Width),height_(Height), length_(Length), color_(clr), drawPosition_(drawPosition) {}

    void createObject() override;
    void applyWaterPhysics(const WaterParams& wp) override {};
    bool isCube() const;
    void draw() override;

protected:
    rp3d::Vector3 halfExtents;
    int width_, height_, length_;
    Color color_;
    std::optional<Vector3> drawPosition_;
};


#endif //RAYLIBTEST_STATICBOXOBJECT_H
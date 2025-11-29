//
// Created by mivashch on 11/27/25.
//

#ifndef RAYLIBTEST_STATICBOXOBJECT_H
#define RAYLIBTEST_STATICBOXOBJECT_H
#include "BaseObject.h"


class StaticBoxObject: public BaseObject {
public:
    StaticBoxObject::StaticBoxObject(rp3d::PhysicsCommon& physicsCommon,
                                  rp3d::PhysicsWorld* world,
                                  const rp3d::Vector3& Extents,
                                  rp3d::Vector3 startPos)
    : BaseObject(physicsCommon, world, startPos),
      halfExtents(Extents) {}

    void createObject() override;
    void applyWaterPhysics(const WaterParams& wp) override {};
    bool isCube() const;

protected:
         rp3d::Vector3 halfExtents;
};


#endif //RAYLIBTEST_STATICBOXOBJECT_H
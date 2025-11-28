//
// Created by mivashch on 11/27/25.
//

#ifndef RAYLIBTEST_STATICBOXOBJECT_H
#define RAYLIBTEST_STATICBOXOBJECT_H
#include "Object.h"


class StaticBoxObject: public BaseObject {
public:
    StaticBoxObject(rp3d::PhysicsCommon& physicsCommon,
                    rp3d::PhysicsWorld* world,
                     const rp3d::Vector3& Extents,
                    rp3d::Vector3 startPos):
                        BaseObject(physicsCommon, world, startPos),
                         halfExtents(Extents){}
    void createObject() override;
    void reset() override;
    bool isCube() const;
    virtual void applyWaterPhysics(const WaterParams& wp) override {};
protected:
         rp3d::Vector3 halfExtents;
};


#endif //RAYLIBTEST_STATICBOXOBJECT_H
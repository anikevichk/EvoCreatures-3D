//
// Created by mivashch on 11/27/25.
//

#include "StaticBoxObject.h"
void StaticBoxObject::createObject() {
    rp3d::Transform tr(startPos, rp3d::Quaternion::identity());
    body = world->createRigidBody(tr);
    body->setType(rp3d::BodyType::STATIC);

    rp3d::BoxShape* shape = physicsCommon.createBoxShape(halfExtents);
    body->addCollider(shape, rp3d::Transform::identity());


}


bool StaticBoxObject::isCube() const {
    return (halfExtents.x == halfExtents.y && halfExtents.y == halfExtents.z);
}

void StaticBoxObject::draw() {
    Vector3 postion;
    if (drawPosition_.has_value()) postion = drawPosition_.value();
    else postion = getRenderPosition();
    DrawCube(postion,width_,height_,length_,color_);
    DrawCubeWires(postion, width_, height_, length_, BLACK);
}





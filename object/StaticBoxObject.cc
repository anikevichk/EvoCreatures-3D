/*
 *Implementation of static box
 *Matvii Ivashchenko
 */

#include "StaticBoxObject.h"
void StaticBoxObject::createObject() {
    rp3d::Transform tr(startPos_, rp3d::Quaternion::identity());
    body_ = world_->createRigidBody(tr);
    body_->setType(rp3d::BodyType::STATIC);

    rp3d::BoxShape* shape = physicsCommon_.createBoxShape(halfExtents_);
    auto* collider = body_->addCollider(
    shape,
    rp3d::Transform::identity()
    );

    collider->setCollisionCategoryBits(CG_WORLD);
    collider->setCollideWithMaskBits(CG_CREATURE);



}

void StaticBoxObject::draw() {
    Vector3 postion;
    if (drawPosition_.has_value()) postion = drawPosition_.value();
    else postion = getRenderPosition();
    DrawCube(postion,width_,height_,length_,color_);
    DrawCubeWires(postion, width_, height_, length_, BLACK);
}





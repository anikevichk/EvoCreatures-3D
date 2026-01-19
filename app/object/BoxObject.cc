/*
 *Implementation for dynamic box object
 *Matvii Ivashchenko
 */

#include "BoxObject.h"
using namespace std;

void BoxObject::createObject() {
    if (massKg_ <= 0.0f) {
        massKg_ = 1.0f;
    }

    rp3d::Transform tr(startPos_, rp3d::Quaternion::identity());
    body_ = world_->createRigidBody(tr);
    body_->setType(rp3d::BodyType::DYNAMIC);
    body_->setLinearDamping(0.05f);
    body_->setAngularDamping(0.05f);


    rp3d::BoxShape* shape = physicsCommon_.createBoxShape(halfExtents_);
    auto* col = body_->addCollider(
    shape,
    rp3d::Transform::identity()
);

    col->setCollisionCategoryBits(CG_CREATURE);
    col->setCollideWithMaskBits(CG_WORLD);



    col->getMaterial().setBounciness(0.0f);
    col->getMaterial().setFrictionCoefficient(0.6f);

    body_->setMass(massKg_);
    body_->updateMassPropertiesFromColliders();
    body_->setLinearDamping(0.05f);
    body_->setAngularDamping(0.05f);


    body_->setIsSleeping(false);
}

void BoxObject::applyWaterPhysics(const WaterParams& wp) {
    if (!body_) return;

    rp3d::Transform t = body_->getTransform();
    rp3d::Vector3 pos = t.getPosition();
    rp3d::Vector3 vel = body_->getLinearVelocity();

    float bottomY = pos.y - halfExtents_.y;
    if (bottomY >= wp.surfaceY) return;

    float depth = wp.surfaceY - bottomY;

    float maxSubmersionDepth = 0.0f;
    float volume = 0.0f;

    maxSubmersionDepth = 2.0f * halfExtents_.y;
    volume = (2.0f * halfExtents_.x) * (2.0f * halfExtents_.y) * (2.0f * halfExtents_.z);

    if (maxSubmersionDepth == 0.0f) return;

    float submersion = min(depth / maxSubmersionDepth, 1.0f);

    float buoyantMagnitude = wp.density * volume * wp.g * submersion;
    rp3d::Vector3 buoyantForce(0.0f, buoyantMagnitude, 0.0f);

    rp3d::Vector3 dragForce = vel * (-wp.dragK);

    body_->applyWorldForceAtCenterOfMass(buoyantForce);
    body_->applyWorldForceAtCenterOfMass(dragForce);

}
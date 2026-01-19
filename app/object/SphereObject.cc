/*
 *Implementation of dynamic Sphere object
 * Matvii Ivashchenko
 */

#include "SphereObject.h"
using namespace std;

void SphereObject::createObject() {
    if (massKg_ <= 0.0f) {
        massKg_ = 1.0f;
    }

    rp3d::Transform tr(startPos_, rp3d::Quaternion::identity());
    body_ = world_->createRigidBody(tr);
    body_->setType(rp3d::BodyType::DYNAMIC);
    body_->setLinearDamping(0.05f);
    body_->setAngularDamping(0.05f);


    rp3d::SphereShape* shape = physicsCommon_.createSphereShape(radius_);
    auto* col = body_->addCollider(
    shape,
    rp3d::Transform::identity()
);

    col->setCollisionCategoryBits(CG_CREATURE);
    col->setCollideWithMaskBits(CG_WORLD);

    col->getMaterial().setBounciness(0.0f);

    col->getMaterial().setFrictionCoefficient(3.0f);

    body_->setMass(massKg_);
    body_->updateMassPropertiesFromColliders();



    body_->setLinearDamping(0.4f);
    body_->setAngularDamping(0.6f);

    body_->setIsSleeping(false);
    body_->setIsAllowedToSleep(false);

}


void SphereObject::applyWaterPhysics(const WaterParams &wp) {
    if (!body_) return;

    rp3d::Transform t = body_->getTransform();
    rp3d::Vector3 pos = t.getPosition();
    rp3d::Vector3 vel = body_->getLinearVelocity();

    float bottomY = static_cast<float>(pos.y) - radius_;
    if (bottomY >= wp.surfaceY) return;

    float depth = wp.surfaceY - bottomY;

    float maxSubmersionDepth = 0.0f;
    float volume = 0.0f;

    maxSubmersionDepth = radius_;
    volume = (4.0f / 3.0f) * 3.14f * pow(radius_, 3);


    if (maxSubmersionDepth == 0.0f) return;

    float submersion = min(depth / maxSubmersionDepth, 1.0f);

    float buoyantMagnitude = wp.density * volume * wp.g * submersion;
    rp3d::Vector3 buoyantForce(0.0f, buoyantMagnitude, 0.0f);

    rp3d::Vector3 dragForce = vel * (-wp.dragK);

    body_->applyWorldForceAtCenterOfMass(buoyantForce);
    body_->applyWorldForceAtCenterOfMass(dragForce);

}

void SphereObject::draw() {
    Vector3 postion;
    if (drawPosition_.has_value()) postion = drawPosition_.value();
    else postion = getRenderPosition();
    DrawSphere(postion, radius_, color_);

}


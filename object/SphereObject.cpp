//
// Created by mivashch on 11/27/25.
//

#include "SphereObject.h"

void SphereObject::createObject() {
    rp3d::Transform tr(startPos, rp3d::Quaternion::identity());
    body = world->createRigidBody(tr);
    body->setType(rp3d::BodyType::DYNAMIC);

    rp3d::SphereShape* shape = physicsCommon.createSphereShape(radius);
    body->addCollider(shape, rp3d::Transform::identity());
    body->updateMassPropertiesFromColliders();
    body->setMass(massKg);

    body->setLocalCenterOfMass(rp3d::Vector3(0.0f, 0.5f, 0.0f));
    //
    // if (!drawPosition_.has_value()) {
    //     drawPosition_ = getRenderPosition();
    // }
}


void SphereObject::applyWaterPhysics(const WaterParams &wp) {
    if (!body) return;

    rp3d::Transform t = body->getTransform();
    rp3d::Vector3 pos = t.getPosition();
    rp3d::Vector3 vel = body->getLinearVelocity();

    float bottomY = static_cast<float>(pos.y) - radius;
    if (bottomY >= wp.surfaceY) return;

    float depth = wp.surfaceY - bottomY;

    float maxSubmersionDepth = 0.0f;
    float volume = 0.0f;

    maxSubmersionDepth = radius;
    volume = (4.0f / 3.0f) * 3.14f * std::pow(radius, 3);


    if (maxSubmersionDepth == 0.0f) return;

    float submersion = std::min(depth / maxSubmersionDepth, 1.0f);

    float buoyantMagnitude = wp.density * volume * wp.g * submersion;
    rp3d::Vector3 buoyantForce(0.0f, buoyantMagnitude, 0.0f);

    rp3d::Vector3 dragForce = vel * (-wp.dragK);

    body->applyWorldForceAtCenterOfMass(buoyantForce);
    body->applyWorldForceAtCenterOfMass(dragForce);

}

void SphereObject::draw() {
    Vector3 postion;
    if (drawPosition_.has_value()) postion = drawPosition_.value();
    else postion = getRenderPosition();
    DrawSphere(postion, radius, color_);

}


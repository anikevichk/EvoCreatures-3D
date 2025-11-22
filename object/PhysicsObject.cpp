#include "PhysicsObject.h"

void PhysicsObject::createBox(rp3d::PhysicsCommon& physicsCommon,
                              rp3d::PhysicsWorld* world,
                              const rp3d::Vector3& halfExtents,
                              float massKg,
                              const rp3d::Vector3& startPos) {
    this->world = world;
    this->halfExtents = halfExtents;

    rp3d::Transform tr(startPos, rp3d::Quaternion::identity());
    body = world->createRigidBody(tr);
    body->setType(rp3d::BodyType::DYNAMIC);

    rp3d::BoxShape* shape = physicsCommon.createBoxShape(halfExtents);
    body->addCollider(shape, rp3d::Transform::identity());
    body->updateMassPropertiesFromColliders();
    body->setMass(massKg);

    body->setLocalCenterOfMass(rp3d::Vector3(0.0f, 0.5f, 0.0f));
}

void PhysicsObject::applyWaterPhysics(const WaterParams& wp) {
    if (!body) return;

    rp3d::Transform t = body->getTransform();
    rp3d::Vector3 pos = t.getPosition();
    rp3d::Vector3 vel = body->getLinearVelocity();

    float bottomY = static_cast<float>(pos.y) - halfExtents.y;
    if (bottomY >= wp.surfaceY) return;

    float depth = wp.surfaceY - bottomY;
    float maxSubmersionDepth = 2.0f * halfExtents.y;

    float submersion = depth / maxSubmersionDepth;

    float buoyantMagnitude = wp.density * wp.volume * wp.g * submersion;

    rp3d::Vector3 buoyantForce(0.0f, buoyantMagnitude, 0.0f);
    rp3d::Vector3 dragForce = vel * (-wp.dragK);

    body->applyWorldForceAtCenterOfMass(buoyantForce);
    body->applyWorldForceAtCenterOfMass(dragForce);
}

Vector3 PhysicsObject::getRenderPosition() const {
    if (!body) return Vector3{0.0f, 0.0f, 0.0f};
    rp3d::Transform t = body->getTransform();
    rp3d::Vector3 p = t.getPosition();
    return Vector3{ static_cast<float>(p.x),
                    static_cast<float>(p.y),
                    static_cast<float>(p.z) };
}

void PhysicsObject::reset() {
    body = nullptr;
    world = nullptr;
    halfExtents = rp3d::Vector3(0, 0, 0);
}

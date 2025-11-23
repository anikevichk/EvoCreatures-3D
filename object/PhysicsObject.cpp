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

void PhysicsObject::createStaticBox(rp3d::PhysicsCommon& physicsCommon,
                                     rp3d::PhysicsWorld* world,
                                     const rp3d::Vector3& halfExtents,
                                     const rp3d::Vector3& startPos) {
    this->world = world;
    this->halfExtents = halfExtents;

    rp3d::Transform tr(startPos, rp3d::Quaternion::identity());
    body = world->createRigidBody(tr);
    body->setType(rp3d::BodyType::STATIC);

    rp3d::BoxShape* shape = physicsCommon.createBoxShape(halfExtents);
    body->addCollider(shape, rp3d::Transform::identity());
}

void PhysicsObject::createSphere(rp3d::PhysicsCommon& physicsCommon,
                                  rp3d::PhysicsWorld* world,
                                  float radius,
                                  float massKg,
                                  const rp3d::Vector3& startPos) {
    this->world = world;

    rp3d::Transform tr(startPos, rp3d::Quaternion::identity());
    body = world->createRigidBody(tr);
    body->setType(rp3d::BodyType::DYNAMIC);

    this->halfExtents = rp3d::Vector3(radius, radius, radius);

    rp3d::SphereShape* shape = physicsCommon.createSphereShape(radius);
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

    float maxSubmersionDepth = 0.0f;
    float volume = 0.0f;

    if (isCube()) {
        maxSubmersionDepth = 2.0f * halfExtents.y;
        volume = (2.0f * halfExtents.x) * (2.0f * halfExtents.y) * (2.0f * halfExtents.z);
    }
    else {
        maxSubmersionDepth = halfExtents.y;
        volume = (4.0f / 3.0f) * 3.14f * std::pow(halfExtents.y, 3);
    }

    if (maxSubmersionDepth == 0.0f) return;

    float submersion = std::min(depth / maxSubmersionDepth, 1.0f);

    float buoyantMagnitude = wp.density * volume * wp.g * submersion;
    rp3d::Vector3 buoyantForce(0.0f, buoyantMagnitude, 0.0f);

    rp3d::Vector3 dragForce = vel * (-wp.dragK);

    body->applyWorldForceAtCenterOfMass(buoyantForce);
    body->applyWorldForceAtCenterOfMass(dragForce);
}

bool PhysicsObject::isCube() const {
    return (halfExtents.x == halfExtents.y && halfExtents.y == halfExtents.z);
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

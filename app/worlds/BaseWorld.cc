/*
Author: Matvii Ivashchenko
Description: Updates muscles and draws debug links, plus extra physics safety checks
*/
#include "BaseWorld.h"
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <raylib.h>
static Vector3 toRl(const rp3d::Vector3& v) {
    return Vector3{ (float)v.x, (float)v.y, (float)v.z };
}

void BaseWorld::drawJointDebug() const {
    constexpr float kAnchorRadius = 0.08f;

    for (const JointDebugVisual& jd : jointDebug_) {
        if (!jd.body1 || !jd.body2) continue;

        const rp3d::Transform t1 = jd.body1->getTransform();
        const rp3d::Transform t2 = jd.body2->getTransform();

        const rp3d::Vector3 a1w = t1 * jd.anchorLocalBody1;
        const rp3d::Vector3 a2w = t2 * jd.anchorLocalBody2;
        const rp3d::Vector3 aw  = (a1w + a2w) * rp3d::decimal(0.5);

        const rp3d::Vector3 p1 = t1.getPosition();
        const rp3d::Vector3 p2 = t2.getPosition();

        const Color c = jd.isMuscle ? ORANGE : YELLOW;

        DrawSphere(toRl(aw), kAnchorRadius, c);
        DrawLine3D(toRl(aw), toRl(p1), c);
        DrawLine3D(toRl(aw), toRl(p2), c);

        DrawSphere(toRl(p1), 0.03f, RED);
        DrawSphere(toRl(p2), 0.03f, RED);

    }
}


void BaseWorld::updateMuscles(float dt) {


    for (Muscle& m : muscles_) {
        if (!m.joint || !m.body1 || !m.body2) continue;


        m.applyForce(dt);
    }
}

void BaseWorld::stabilizePhysics() {
    if (!objectManager_) return;

    constexpr float MAX_ANGULAR_VELOCITY = 2.5f;
    constexpr float MAX_ANGULAR_VELOCITY_SPHERE = 1.5f;
    constexpr float MAX_LINEAR_VELOCITY = 8.0f;
    constexpr float MAX_JOINT_DISTANCE = 5.0f;
    constexpr float MIN_QUATERNION_LENGTH = 1e-5f;

    for (const auto& obj : objectManager_->getObjects()) {
        if (!obj) continue;

        rp3d::RigidBody* body = obj->body();
        if (!body || body->getType() != rp3d::BodyType::DYNAMIC) continue;


        rp3d::Vector3 linVel = body->getLinearVelocity();
        float linVelLength = linVel.length();

        if (linVelLength > MAX_LINEAR_VELOCITY) {
            rp3d::Vector3 clampedLinVel = linVel * (MAX_LINEAR_VELOCITY / linVelLength);
            body->setLinearVelocity(clampedLinVel);
        }


        rp3d::Vector3 angVel = body->getAngularVelocity();
        float angVelLength = angVel.length();


        float maxAngVel = (angVelLength > MAX_ANGULAR_VELOCITY_SPHERE) ? MAX_ANGULAR_VELOCITY_SPHERE : MAX_ANGULAR_VELOCITY;

        if (angVelLength > maxAngVel) {
            rp3d::Vector3 clampedAngVel = angVel * (maxAngVel / angVelLength);
            body->setAngularVelocity(clampedAngVel);
        }


        rp3d::Transform transform = body->getTransform();
        rp3d::Quaternion orientation = transform.getOrientation();


        float qLengthSq = orientation.lengthSquare();
        float qLength = std::sqrt(qLengthSq);


        if (qLengthSq < MIN_QUATERNION_LENGTH * MIN_QUATERNION_LENGTH ||
            std::isnan(qLength) || std::isinf(qLength) || qLength < MIN_QUATERNION_LENGTH) {

            transform.setOrientation(rp3d::Quaternion::identity());
            body->setTransform(transform);

            body->setAngularVelocity(rp3d::Vector3(0, 0, 0));
        } else if (std::abs(qLength - 1.0f) > 0.01f) {

            rp3d::Quaternion normalized = orientation;
            normalized.normalize();
            transform.setOrientation(normalized);
            body->setTransform(transform);
        }
    }


    for (auto& muscle : muscles_) {
        if (!muscle.body1 || !muscle.body2) continue;

        muscle.updateLength();



        if (muscle.currentLength > muscle.maxLength * 1.05f && muscle.maxLength > 0.0f) {

            rp3d::Transform t1 = muscle.body1->getTransform();
            rp3d::Transform t2 = muscle.body2->getTransform();

            rp3d::Vector3 anchor1World = t1 * muscle.anchorLocal1;
            rp3d::Vector3 anchor2World = t2 * muscle.anchorLocal2;

            rp3d::Vector3 direction = anchor2World - anchor1World;
            float len = direction.length();

            if (len > 1e-6f) {
                direction /= len;


                float targetLen = muscle.maxLength;
                float pullBack = muscle.currentLength - targetLen;

                if (pullBack > 0.01f) {

                    float emergencyForce = -pullBack * muscle.maxForce * 6.0f;
                    emergencyForce = std::clamp(emergencyForce, -muscle.maxForce * 4.0f, 0.0f);

                    rp3d::Vector3 force = direction * emergencyForce;
                    muscle.body1->applyWorldForceAtCenterOfMass(force);
                    muscle.body2->applyWorldForceAtCenterOfMass(-force);


                    rp3d::Vector3 vel1 = muscle.body1->getLinearVelocity();
                    rp3d::Vector3 vel2 = muscle.body2->getLinearVelocity();
                    rp3d::Vector3 relVel = vel2 - vel1;
                    float velAlongDirection = relVel.dot(direction);

                    if (velAlongDirection > 0.05f) {

                        rp3d::Vector3 velReduction = direction * (-velAlongDirection * 0.95f);
                        rp3d::Vector3 newVel1 = vel1 + velReduction * 0.5f;
                        rp3d::Vector3 newVel2 = vel2 - velReduction * 0.5f;
                        muscle.body1->setLinearVelocity(newVel1);
                        muscle.body2->setLinearVelocity(newVel2);
                    }
                }
            }
        }
    }
}

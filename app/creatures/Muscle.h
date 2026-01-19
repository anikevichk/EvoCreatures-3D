/*
Author: Matvii Ivashchenko
Description: Controls a joint like a muscle by applying forces to move it
*/
#pragma once
#include <reactphysics3d/reactphysics3d.h>
#include <cmath>
#include <algorithm>

struct Muscle {
    rp3d::HingeJoint* joint = nullptr;
    rp3d::RigidBody* body1 = nullptr;
    rp3d::RigidBody* body2 = nullptr;
    rp3d::Vector3 anchorLocal1{0, 0, 0};
    rp3d::Vector3 anchorLocal2{0, 0, 0};


    float restLength = 0.0f;
    float minLength = 0.0f;
    float maxLength = 0.0f;
    float currentLength = 0.0f;
    float targetLength = 0.0f;
    float maxForce = 40.0f;
    float contractionSpeed = 1.5f;

    bool contracted = false;


    void updateLength() {
        if (!body1 || !body2) return;

        rp3d::Transform t1 = body1->getTransform();
        rp3d::Transform t2 = body2->getTransform();

        rp3d::Vector3 anchor1World = t1 * anchorLocal1;
        rp3d::Vector3 anchor2World = t2 * anchorLocal2;

        rp3d::Vector3 diff = anchor2World - anchor1World;
        currentLength = diff.length();
    }


    float getTargetLengthWorld() const {
        return minLength + targetLength * (maxLength - minLength);
    }


    void applyForce(float dt) {
        if (!body1 || !body2 || !joint) return;

        updateLength();

        float targetLen = getTargetLengthWorld();
        float error = targetLen - currentLength;


        if (std::abs(error) < 0.005f) {
            joint->enableMotor(true);
            joint->setMaxMotorTorque(maxForce * 0.05f);
            joint->setMotorSpeed(0.0f);
            return;
        }


        rp3d::Transform t1 = body1->getTransform();
        rp3d::Transform t2 = body2->getTransform();

        rp3d::Vector3 anchor1World = t1 * anchorLocal1;
        rp3d::Vector3 anchor2World = t2 * anchorLocal2;

        rp3d::Vector3 direction = anchor2World - anchor1World;
        float len = direction.length();

        if (len < 1e-6f) return;

        direction /= len;



        rp3d::Vector3 vel1 = body1->getLinearVelocity();
        rp3d::Vector3 vel2 = body2->getLinearVelocity();
        rp3d::Vector3 relVel = vel2 - vel1;
        float velAlongDirection = relVel.dot(direction);


        float kp = contractionSpeed * maxForce * 0.7f;
        float kd = maxForce * 0.4f;
        float forceMagnitude = error * kp - velAlongDirection * kd;
        forceMagnitude = std::clamp(forceMagnitude, -maxForce, maxForce);


        if (currentLength > maxLength && maxLength > 0.0f) {

            float overstretch = currentLength - maxLength;
            float emergencyForce = -overstretch * maxForce * 5.0f;

            forceMagnitude = std::min(forceMagnitude, emergencyForce);

            if (velAlongDirection > 0.0f) {

                forceMagnitude -= velAlongDirection * maxForce * 2.0f;
            }
        }


        if (currentLength < minLength) {

            float overcompress = minLength - currentLength;
            float emergencyForce = overcompress * maxForce * 3.0f;

            forceMagnitude = std::max(forceMagnitude, emergencyForce);
        }


        forceMagnitude = std::clamp(forceMagnitude, -maxForce, maxForce);



        rp3d::Vector3 force = direction * forceMagnitude;

        body1->applyWorldForceAtCenterOfMass(force);
        body2->applyWorldForceAtCenterOfMass(-force);



        float angleError = 0.0f;
        if (restLength > 1e-6f) {

            angleError = error / restLength;
        }

        float motorSpeed = std::clamp(angleError * contractionSpeed * 0.5f, -3.0f, 3.0f);

        joint->enableMotor(true);
        joint->setMaxMotorTorque(maxForce * 0.5f);
        joint->setMotorSpeed(motorSpeed);
    }
};

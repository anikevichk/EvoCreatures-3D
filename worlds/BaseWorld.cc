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


void BaseWorld::updateMuscles(float /*dt*/) {

    int signal = 0;

    if (IsKeyDown(KEY_N)) {
        signal = +1;
    }
    else if (IsKeyDown(KEY_V)) {
        signal = -1;
    }
    else {
        signal = 0;
    }

    for (Muscle& m : muscles_) {
        auto* joint = m.joint;
        if (!joint) continue;

        if (signal == 0) {
            joint->enableMotor(false);
            continue;
        }

        bool wantContract = (signal > 0);
        float targetAngle = wantContract ? -0.6f : 0.0f;

        float error = targetAngle - joint->getAngle();

        if (std::abs(error) < 0.01f) {
            joint->enableMotor(false);
            m.contracted = wantContract;
            continue;
        }

        joint->enableMotor(true);
        joint->setMaxMotorTorque(40.0f);
        joint->setMotorSpeed(-signal * 1.0f);
    }
}

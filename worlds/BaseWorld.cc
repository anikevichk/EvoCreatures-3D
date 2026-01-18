#include "BaseWorld.h"
#include <cstdlib>   // rand
#include <cmath>
#include <algorithm>
#include <raylib.h>   // ⬅️ ВАЖЛИВО

void BaseWorld::updateMuscles(float /*dt*/) {

    int signal = 0;

    // ⌨️ КЕРУВАННЯ З КЛАВІАТУРИ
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
        rp3d::HingeJoint* joint = m.joint;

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
        joint->setMaxMotorTorque(10.0f);
        joint->setMotorSpeed(signal * 5.0f);
    }
}

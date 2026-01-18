#include "BaseWorld.h"
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <raylib.h>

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
        joint->setMaxMotorTorque(5.0f);
        joint->setMotorSpeed(-signal * 2.0f);
    }
}

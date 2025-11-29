//
// Created by mivashch on 11/27/25.
//
#include "BaseObject.h"


Vector3 BaseObject::getRenderPosition() const {
    if (!body) return Vector3{0.0f, 0.0f, 0.0f};
    rp3d::Transform t = body->getTransform();
    rp3d::Vector3 p = t.getPosition();

    return Vector3{ (p.x),
                    (p.y),
                    (p.z) };
}

// void BaseObject::reset() {
//     body = nullptr;
//     world = nullptr;
// }



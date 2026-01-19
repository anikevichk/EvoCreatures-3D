/*
Implementation for base object, function shared by all objects
Matvii Ivashchenko
*/
#include "BaseObject.h"


Vector3 BaseObject::getRenderPosition() const {
    if (!body_) return Vector3{0.0f, 0.0f, 0.0f};
    rp3d::Transform t = body_->getTransform();
    rp3d::Vector3 p = t.getPosition();

    return Vector3{
    (p.x),
    (p.y),
    (p.z)
    };
}
rp3d::RigidBody* BaseObject::body() const {
    return body_;
}


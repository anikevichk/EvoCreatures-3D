/*
 *Implementation of Object manager, it saves all objects_, can draw them
 *some more possibilities will be added
 *Matvii Ivashchenko
 */

#include "ObjectManager.hpp"

using namespace std;

void ObjectManager::drawAll() {
    for (auto it = objects_.begin(); it != objects_.end(); ++it) {
        (*it)->draw();
    }
}

void ObjectManager::clearObjects(rp3d::PhysicsWorld* pw) {
    for (auto& obj : objects_) {
        if (obj) obj->destroyBody(pw);
    }
    objects_.clear();
}


const vector<unique_ptr<BaseObject> > &ObjectManager::getObjects() const {
    return objects_;
}

const unique_ptr<BaseObject>& ObjectManager::getObject(int index) const {
    return objects_[index];
}
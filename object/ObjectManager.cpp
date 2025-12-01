//
// Created by mivashch on 11/28/25.
//

#include "ObjectManager.h"

void ObjectManager::drawAll() {
    for (auto it = objects.begin(); it != objects.end(); ++it) {
        (*it)->draw();
    }
}

void ObjectManager::clearObjects() {
        objects.clear();
}

const std::vector<std::unique_ptr<BaseObject> > &ObjectManager::getObjects() const {
    return objects;
}

const std::unique_ptr<BaseObject>& ObjectManager::getObject(int index) const {
    return objects[index];
}
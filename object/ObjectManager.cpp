//
// Created by mivashch on 11/28/25.
//

#include "ObjectManager.h"

void ObjectManager::drawAll() {
    for (auto it = objects.begin(); it != objects.end(); ++it) {
        (*it)->draw();
    }
}

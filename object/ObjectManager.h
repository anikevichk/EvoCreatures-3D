//
// Created by mivashch on 11/28/25.
//

#ifndef RAYLIBTEST_OBJECTMANAGER_H
#define RAYLIBTEST_OBJECTMANAGER_H
#pragma once
#include "Object.h"
#include <vector>

class ObjectManager {
public:
    template< typename T, typename... Args >
    T& create(Args&&... args) {
        auto obj = std::make_unique<T>(std::forward<Args>(args)...);
        obj->createObject();
        T& ref = *obj;
        objects.emplace_back(std::move(obj));
        return ref;
    }
// private:
    std::vector<std::unique_ptr<BaseObject>> objects;

};


#endif //RAYLIBTEST_OBJECTMANAGER_H
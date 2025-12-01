//
// Created by mivashch on 11/28/25.
//

#pragma once
#include "BaseObject.h"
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

    const std::vector<std::unique_ptr<BaseObject>>& getObjects() const;
    const std::unique_ptr<BaseObject>& getObject(int index) const;

    void clearObjects();
    void drawAll();

private:
    std::vector<std::unique_ptr<BaseObject>> objects;
};


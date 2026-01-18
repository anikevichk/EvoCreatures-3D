/*
 *Declaration of Object manager, adding and managing of objects_
 *Matvii Ivashchenko
*/

#pragma once
#include <vector>
#include "BaseObject.h"

class ObjectManager {
public:
    template< typename T, typename... Args >
    T& create(Args&&... args) {
        auto obj = std::make_unique<T>(std::forward<Args>(args)...);
        obj->createObject();
        T& ref = *obj;
        objects_.emplace_back(std::move(obj));
        return ref;
    }

    const std::vector<std::unique_ptr<BaseObject>>& getObjects() const;
    const std::unique_ptr<BaseObject>& getObject(int index) const;

    void clearObjects(rp3d::PhysicsWorld* pw);
    void drawAll();

private:
    std::vector<std::unique_ptr<BaseObject>> objects_;
};


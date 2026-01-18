#include "CreatureBuilder.h"

#include "../object/BoxObject.h"
#include "../object/SphereObject.h"
#include <cassert>
#include <cmath>

bool CreatureBuilder::hasMuscle(const Genome& genome, int parent, int child) {
    for (const auto& m : genome.muscles) {
        if (m.parent == parent && m.child == child)
            return true;
    }
    return false;
}

CreatureInstance CreatureBuilder::build(
    const Genome& genome,
    BaseWorld& world,
    const Vector3& position,
    Context& app) {
    CreatureInstance creature;

    auto* om = world.objectManager_;
    assert(om);

    const int n = static_cast<int>(genome.genes.size());
    creature.objectIndices.resize(n, -1);

    std::vector<Vector3> worldPositions(n);

    auto radiusOf = [](const Gene& gg) -> float {
        if (gg.type == ShapeType::Sphere) return gg.size;
        return std::sqrt(3.0f) * gg.extents.x;
    };

    for (int i = 0; i < n; ++i) {
        const Gene& g = genome.genes[i];

        if (g.parent == -1) {
            worldPositions[i] = position;
            continue;
        }

        const Vector3& p = worldPositions[g.parent];

        Vector3 dir = g.offset;
        float len = std::sqrt(dir.x*dir.x + dir.y*dir.y + dir.z*dir.z);
        if (len < 1e-4f) { dir = {1, 0, 0}; len = 1.0f; }

        dir.x /= len; dir.y /= len; dir.z /= len;

        float dist = radiusOf(genome.genes[g.parent]) + radiusOf(g) + 0.05f;

        auto dist3 = [](Vector3 a, Vector3 b) {
            float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
            return std::sqrt(dx*dx + dy*dy + dz*dz);
        };

        Vector3 pos = { p.x + dir.x*dist, p.y + dir.y*dist, p.z + dir.z*dist };

        for (int tries = 0; tries < 12; ++tries) {
            bool ok = true;
            for (int j = 0; j < i; ++j) {
                float minD = radiusOf(genome.genes[j]) + radiusOf(g) + 0.05f;
                if (dist3(pos, worldPositions[j]) < minD) { ok = false; break; }
            }
            if (ok) break;

            dist += 0.10f;
            pos = { p.x + dir.x*dist, p.y + dir.y*dist, p.z + dir.z*dist };
        }

        worldPositions[i] = pos;

    }

    for (int i = 0; i < n; ++i) {
        const Gene& g = genome.genes[i];
        const Vector3& wp = worldPositions[i];

        if (g.type == ShapeType::Cube) {
            om->create<BoxObject>(
                app.physics(),
                app.physicsWorld(),
                g.extents,
                g.mass,
                rp3d::Vector3(wp.x, wp.y, wp.z),
                g.sides.x, g.sides.y, g.sides.z,
                RED
            );
        } else {
            om->create<SphereObject>(
                app.physics(),
                app.physicsWorld(),
                g.size,
                g.mass,
                rp3d::Vector3(wp.x, wp.y, wp.z),
                BLUE
            );
        }

        int index = static_cast<int>(om->getObjects().size()) - 1;
        creature.objectIndices[i] = index;
        if (g.parent == -1) creature.rootIndex = index;
    }

    for (int i = 0; i < n; ++i) {
        const Gene& g = genome.genes[i];
        if (g.parent < 0) continue;

        int parentIdx = creature.objectIndices[g.parent];
        int childIdx  = creature.objectIndices[i];

        auto* parentObj = om->getObject(parentIdx).get();
        auto* childObj  = om->getObject(childIdx).get();

        rp3d::RigidBody* parentBody = parentObj->body();
        rp3d::RigidBody* childBody  = childObj->body();

        parentBody->setLinearDamping(0.8f);
        parentBody->setAngularDamping(0.8f);
        childBody->setLinearDamping(0.8f);
        childBody->setAngularDamping(0.8f);


        rp3d::Vector3 parentPos = parentBody->getTransform().getPosition();
        rp3d::Vector3 childPos  = childBody->getTransform().getPosition();

        rp3d::Vector3 anchor = (parentPos + childPos) * 0.5f;
        rp3d::Vector3 axis(1.0f, 0.0f, 0.0f);

        bool muscleHere = hasMuscle(genome, g.parent, i);

        if (!muscleHere) {
            rp3d::FixedJointInfo info(parentBody, childBody, anchor);
            info.isCollisionEnabled = false;

            rp3d::Joint* j = app.physicsWorld()->createJoint(info);
            world.joints_.push_back(j);
        } else {
            rp3d::HingeJointInfo info(parentBody, childBody, anchor, axis);
            info.isCollisionEnabled = false;

            info.isMotorEnabled = false;

            info.isLimitEnabled = true;
            info.minAngleLimit = -0.6f;
            info.maxAngleLimit =  0.6f;

            rp3d::Joint* j = app.physicsWorld()->createJoint(info);
            world.joints_.push_back(j);
            world.muscles_.push_back(Muscle{ static_cast<rp3d::HingeJoint*>(j) });
        }
    }

    return creature;
}

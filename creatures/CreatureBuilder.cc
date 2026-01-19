#include "CreatureBuilder.h"

#include "../object/BoxObject.h"
#include "../object/SphereObject.h"
#include <cassert>
#include <cmath>
#include <cstdint>

constexpr float GROUND_Y = 0.0f;
constexpr float EPS = 0.05f;

auto halfHeight = [](const Gene& g)->float {
    return (g.type == ShapeType::Sphere) ? (g.size * 0.5f) : (float)g.extents.y;
};

static void safeNormalize(rp3d::Vector3& v, const rp3d::Vector3& fallback) {
    const rp3d::decimal len2 = v.lengthSquare();
    if (len2 <= rp3d::decimal(1e-10)) { v = fallback; return; }
    const rp3d::decimal len = std::sqrt(len2);
    if (len <= rp3d::decimal(1e-5))   { v = fallback; return; }
    v /= len;
}

static rp3d::Vector3 computeAnchorOnParentSurface(
    const Gene& parentGene,
    const rp3d::Transform& parentTr,
    const rp3d::Vector3& childPosWorld,
    rp3d::Vector3& outNormalWorld
) {
    const rp3d::Vector3 parentPos = parentTr.getPosition();

    if (parentGene.type == ShapeType::Sphere) {
        rp3d::Vector3 n = childPosWorld - parentPos;
        if (n.lengthSquare() < rp3d::decimal(1e-8)) n = rp3d::Vector3(1,0,0);
        safeNormalize(n, rp3d::Vector3(1,0,0));;
        outNormalWorld = n;
        return parentPos + n * parentGene.size;
    }

    const rp3d::Quaternion q = parentTr.getOrientation();
    const rp3d::Vector3 half = parentGene.extents;

    rp3d::Vector3 dir = childPosWorld - parentPos;
    if (dir.lengthSquare() < rp3d::decimal(1e-8)) dir = rp3d::Vector3(1,0,0);
    safeNormalize(dir, rp3d::Vector3(1,0,0));

    auto safeT = [](rp3d::decimal halfAxis, rp3d::decimal d) {
        const rp3d::decimal ad = std::abs(d);
        return (ad < rp3d::decimal(1e-6)) ? rp3d::decimal(1e30) : (halfAxis / ad);
    };

    const rp3d::decimal tx = safeT(half.x, dir.x);
    const rp3d::decimal ty = safeT(half.y, dir.y);
    const rp3d::decimal tz = safeT(half.z, dir.z);

    int ax = 0;
    rp3d::decimal t = tx;
    if (ty < t) { t = ty; ax = 1; }
    if (tz < t) { t = tz; ax = 2; }

    rp3d::Vector3 anchorLocal = dir * t;

    rp3d::Vector3 normalLocal(0,0,0);
    if (ax == 0) normalLocal = rp3d::Vector3((anchorLocal.x >= 0) ? 1 : -1, 0, 0);
    if (ax == 1) normalLocal = rp3d::Vector3(0, (anchorLocal.y >= 0) ? 1 : -1, 0);
    if (ax == 2) normalLocal = rp3d::Vector3(0, 0, (anchorLocal.z >= 0) ? 1 : -1);

    outNormalWorld = q * normalLocal;
    return parentPos + (q * anchorLocal);
}

static constexpr std::uint16_t CAT_WORLD    = 0x0001;
static constexpr std::uint16_t CAT_CREATURE = 0x0002;

static void setCreatureNoSelfCollision(rp3d::RigidBody* b) {
    const int n = b->getNbColliders();
    for (int i = 0; i < n; ++i) {
        auto* c = b->getCollider(i);
        c->setCollisionCategoryBits(CAT_CREATURE);
        c->setCollideWithMaskBits(CAT_WORLD);
    }
}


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
        if (gg.type == ShapeType::Sphere) return gg.size * 0.5;
        return std::sqrt(3.0f) * gg.extents.x;
    };

    for (int i = 0; i < n; ++i) {
        const Gene& g = genome.genes[i];

        if (g.parent == -1) {
            worldPositions[i] = position;
            worldPositions[i].y = std::max(worldPositions[i].y, GROUND_Y + halfHeight(g) + EPS);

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
        pos.y = std::max(pos.y, GROUND_Y + halfHeight(g) + EPS);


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
                BLUE
            );
        } else {
            om->create<SphereObject>(
                app.physics(),
                app.physicsWorld(),
                g.size * 0.5,
                g.mass,
                rp3d::Vector3(wp.x, wp.y, wp.z),
                BLUE
            );
        }


        int index = static_cast<int>(om->getObjects().size()) - 1;
        creature.objectIndices[i] = index;
        if (g.parent == -1) creature.rootIndex = index;

        auto* obj = om->getObject(index).get();
        setCreatureNoSelfCollision(obj->body());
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

        parentBody->setLinearDamping(0.05f);
        parentBody->setAngularDamping(0.05f);
        childBody->setLinearDamping(0.05f);
        childBody->setAngularDamping(0.05f);

        parentBody->setIsAllowedToSleep(false);
        childBody->setIsAllowedToSleep(false);
        parentBody->setIsSleeping(false);
        childBody->setIsSleeping(false);



        rp3d::Vector3 parentPos = parentBody->getTransform().getPosition();
        rp3d::Vector3 childPos  = childBody->getTransform().getPosition();

        rp3d::Vector3 normalWorld;
        rp3d::Vector3 anchor = computeAnchorOnParentSurface(
            genome.genes[g.parent],
            parentBody->getTransform(),
            childPos,
            normalWorld
        );

        rp3d::Vector3 axis = normalWorld.cross(rp3d::Vector3(0, 1, 0));
        if (axis.lengthSquare() < rp3d::decimal(1e-8)) {
            axis = normalWorld.cross(rp3d::Vector3(0, 0, 1));
        }
        if (axis.lengthSquare() < rp3d::decimal(1e-8)) axis = rp3d::Vector3(1,0,0);
        else safeNormalize(axis, rp3d::Vector3(1,0,0));

        if (axis.dot(rp3d::Vector3(0, 1, 0)) < 0) axis = -axis;


        bool muscleHere = hasMuscle(genome, g.parent, i);



        rp3d::Joint* j = nullptr;

        if (!muscleHere) {
            rp3d::FixedJointInfo info(parentBody, childBody, anchor);
            info.isCollisionEnabled = false;
            j = app.physicsWorld()->createJoint(info);
        } else {
            // axis must be non-zero
            if (axis.lengthSquare() < rp3d::decimal(1e-12)) {
                axis = rp3d::Vector3(0, 0, 1);
            }

            rp3d::HingeJointInfo info(parentBody, childBody, anchor, axis);
            info.isCollisionEnabled = false;
            info.isMotorEnabled = false;
            info.isLimitEnabled = true;
            info.minAngleLimit = -0.6f;
            info.maxAngleLimit =  0.6f;

            j = app.physicsWorld()->createJoint(info);
            world.muscles_.push_back(Muscle{ static_cast<rp3d::HingeJoint*>(j) });
        }

        world.joints_.push_back(j);

        const rp3d::Vector3 anchorLocal1 = parentBody->getTransform().getInverse() * anchor;
        const rp3d::Vector3 anchorLocal2 = childBody->getTransform().getInverse() * anchor;
        world.jointDebug_.push_back(
            BaseWorld::JointDebugVisual{ parentBody, childBody, anchorLocal1, anchorLocal2, muscleHere }
        );

    }

    return creature;
}

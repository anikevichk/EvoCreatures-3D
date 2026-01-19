#include "CreatureBuilder.h"

#include "../object/BoxObject.h"
#include "../object/SphereObject.h"
#include <cassert>
#include <cmath>
#include <cstdint>
#include <algorithm>

constexpr float GROUND_Y = 0.0f;
constexpr float EPS_GROUND = 0.05f;   // зазор от земли
constexpr float EPS_LINK   = 0.01f;   // маленький зазор в связке (можно 0.0f)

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

static rp3d::decimal safeT(rp3d::decimal halfAxis, rp3d::decimal d) {
    const rp3d::decimal ad = std::abs(d);
    return (ad < rp3d::decimal(1e-6)) ? rp3d::decimal(1e30) : (halfAxis / ad);
}

// --- ВАЖНО: расстояние до поверхности вдоль ЛУЧА (ray) ---
// Для sphere: радиус.
// Для box: t = min(hx/|nx|, hy/|ny|, hz/|nz|). Это совпадает с computeAnchorOnParentSurface().
static float surfaceDistanceAlong(const Gene& g, const rp3d::Vector3& dirUnit) {
    rp3d::Vector3 n = dirUnit; // предполагаем нормализован
    if (g.type == ShapeType::Sphere) {
        return g.size * 0.5f; // size = диаметр
    }
    const rp3d::Vector3 half = g.extents;
    const rp3d::decimal tx = safeT(half.x, n.x);
    const rp3d::decimal ty = safeT(half.y, n.y);
    const rp3d::decimal tz = safeT(half.z, n.z);
    const rp3d::decimal t  = std::min(tx, std::min(ty, tz));
    return (float)t;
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
        safeNormalize(n, rp3d::Vector3(1,0,0));
        outNormalWorld = n;
        return parentPos + n * (parentGene.size * 0.5f);
    }

    const rp3d::Quaternion q = parentTr.getOrientation();
    const rp3d::Vector3 half = parentGene.extents;

    rp3d::Vector3 dirWorld = childPosWorld - parentPos;
    if (dirWorld.lengthSquare() < rp3d::decimal(1e-8)) dirWorld = rp3d::Vector3(1,0,0);
    safeNormalize(dirWorld, rp3d::Vector3(1,0,0));

    // направление в ЛОКАЛЬНЫЕ координаты бокса
    rp3d::Vector3 dirLocal = q.getInverse() * dirWorld;

    const rp3d::decimal tx = safeT(half.x, dirLocal.x);
    const rp3d::decimal ty = safeT(half.y, dirLocal.y);
    const rp3d::decimal tz = safeT(half.z, dirLocal.z);

    int ax = 0;
    rp3d::decimal t = tx;
    if (ty < t) { t = ty; ax = 1; }
    if (tz < t) { t = tz; ax = 2; }

    rp3d::Vector3 anchorLocal = dirLocal * t;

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
        if (m.parent == parent && m.child == child) return true;
    }
    return false;
}

CreatureInstance CreatureBuilder::build(
    const Genome& genome,
    BaseWorld& world,
    const Vector3& position,
    Context& app
) {
    CreatureInstance creature;

    auto* om = world.objectManager_;
    assert(om);

    const int n = static_cast<int>(genome.genes.size());
    creature.objectIndices.resize(n, -1);

    std::vector<Vector3> worldPositions(n);

    // bounding radius для грубой проверки пересечений при расстановке
    auto boundRadius = [](const Gene& gg) -> float {
        if (gg.type == ShapeType::Sphere) return gg.size * 0.5f;
        const float x = (float)gg.extents.x, y = (float)gg.extents.y, z = (float)gg.extents.z;
        return std::sqrt(x*x + y*y + z*z);
    };

    auto dist3 = [](Vector3 a, Vector3 b) {
        float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
        return std::sqrt(dx*dx + dy*dy + dz*dz);
    };

    // ---------- Расстановка позиций ----------
    for (int i = 0; i < n; ++i) {
        const Gene& g = genome.genes[i];

        if (g.parent == -1) {
            worldPositions[i] = position;
            worldPositions[i].y = std::max(worldPositions[i].y, GROUND_Y + halfHeight(g) + EPS_GROUND);
            continue;
        }

        const Vector3& p = worldPositions[g.parent];

        Vector3 dir = g.offset;
        float len = std::sqrt(dir.x*dir.x + dir.y*dir.y + dir.z*dir.z);
        if (len < 1e-4f) { dir = {1, 0, 0}; len = 1.0f; }
        dir.x /= len; dir.y /= len; dir.z /= len;

        rp3d::Vector3 nrm(dir.x, dir.y, dir.z);
        safeNormalize(nrm, rp3d::Vector3(1,0,0));

        const Gene& pg = genome.genes[g.parent];

        // базовая дистанция: поверхность-parent -> поверхность-child по одному и тому же правилу (ray-distance)
        float dp = surfaceDistanceAlong(pg,  nrm);
        float dc = surfaceDistanceAlong(g,  -nrm);

        // если упираемся в землю — поднимаем направление и пересчитываем
        auto ensureAboveGround = [&](rp3d::Vector3& nTry) {
            Vector3 posTest = { p.x + (float)nTry.x * (dp + dc + EPS_LINK),
                                p.y + (float)nTry.y * (dp + dc + EPS_LINK),
                                p.z + (float)nTry.z * (dp + dc + EPS_LINK) };
            float minY = GROUND_Y + halfHeight(g) + EPS_GROUND;
            if (posTest.y < minY) {
                nTry.y = std::abs((float)nTry.y) + 0.35f;
                safeNormalize(nTry, rp3d::Vector3(0,1,0));
                dp = surfaceDistanceAlong(pg,  nTry);
                dc = surfaceDistanceAlong(g,  -nTry);
            }
        };

        ensureAboveGround(nrm);

        // небольшая попытка разрулить пересечения с уже поставленными телами
        float extra = 0.0f;
        Vector3 pos{};
        for (int tries = 0; tries < 12; ++tries) {
            float dist = dp + dc + EPS_LINK + extra;

            pos = { p.x + (float)nrm.x * dist,
                    p.y + (float)nrm.y * dist,
                    p.z + (float)nrm.z * dist };

            float minY = GROUND_Y + halfHeight(g) + EPS_GROUND;
            if (pos.y < minY) {
                // поднимаем направление и пробуем заново
                ensureAboveGround(nrm);
                continue;
            }

            bool ok = true;
            for (int j = 0; j < i; ++j) {
                float minD = boundRadius(genome.genes[j]) + boundRadius(g) + 0.02f;
                if (dist3(pos, worldPositions[j]) < minD) { ok = false; break; }
            }
            if (ok) break;

            extra += 0.05f;
        }

        worldPositions[i] = pos;
    }

    // ---------- Создание тел ----------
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
                g.size * 0.5f,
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

    // ---------- Создание joint-ов ----------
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

        rp3d::Vector3 childPos = childBody->getTransform().getPosition();

        rp3d::Vector3 normalWorld;
        rp3d::Vector3 anchor = computeAnchorOnParentSurface(
            genome.genes[g.parent],
            parentBody->getTransform(),
            childPos,
            normalWorld
        );

        rp3d::Vector3 axis = normalWorld.cross(rp3d::Vector3(0, 1, 0));
        if (axis.lengthSquare() < rp3d::decimal(1e-8)) axis = normalWorld.cross(rp3d::Vector3(0, 0, 1));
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
            if (axis.lengthSquare() < rp3d::decimal(1e-12)) axis = rp3d::Vector3(0, 0, 1);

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

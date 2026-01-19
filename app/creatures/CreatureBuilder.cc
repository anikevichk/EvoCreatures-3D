/*
Author: Matvii Ivashchenko
Description: : Builds a creature in the physics world from a genome (creates parts, joints, muscles)
*/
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

static bool isFinite(const rp3d::Vector3& v) {
    return std::isfinite((float)v.x) && std::isfinite((float)v.y) && std::isfinite((float)v.z);
}

static void safeNormalize(rp3d::Vector3& v, const rp3d::Vector3& fallback) {
    if (!isFinite(v)) { v = fallback; return; }
    rp3d::decimal len2 = v.lengthSquare();
    if (!std::isfinite((double)len2) || len2 <= rp3d::decimal(1e-12)) { v = fallback; return; }
    v *= rp3d::decimal(1) / std::sqrt((double)len2);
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
        return parentPos + n * (parentGene.size * 0.5f);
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
        return std::sqrt(
            gg.extents.x * gg.extents.x +
            gg.extents.y * gg.extents.y +
            gg.extents.z * gg.extents.z
);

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

        rp3d::Vector3 parentPos(
    worldPositions[g.parent].x,
    worldPositions[g.parent].y,
    worldPositions[g.parent].z
);


        rp3d::Vector3 n(dir.x, dir.y, dir.z);
        safeNormalize(n, rp3d::Vector3(1,0,0));


        rp3d::Vector3 dummyNormal;
        rp3d::Vector3 anchor = computeAnchorOnParentSurface(
            genome.genes[g.parent],
            rp3d::Transform(parentPos, rp3d::Quaternion::identity()),
            parentPos + n,
            dummyNormal
        );


        float childRadius;
        if (g.type == ShapeType::Sphere) {
            childRadius = g.size * 0.5f;
        } else {
            rp3d::Vector3 absN(std::abs(n.x), std::abs(n.y), std::abs(n.z));
            childRadius =
                absN.x * g.extents.x +
                absN.y * g.extents.y +
                absN.z * g.extents.z;
        }


        rp3d::Vector3 childPos = anchor + n * childRadius;

        Vector3 pos = {
            (float)childPos.x,
            (float)childPos.y,
            (float)childPos.z
        };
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


        const Gene& parentGene = genome.genes[g.parent];
        const Gene& childGene = g;

        if (parentGene.type == ShapeType::Sphere) {
            parentBody->setLinearDamping(0.4f);
            parentBody->setAngularDamping(0.6f);
        } else {
            parentBody->setLinearDamping(0.05f);
            parentBody->setAngularDamping(0.05f);
        }

        parentBody->setIsAllowedToSleep(false);
        childBody->setIsAllowedToSleep(false);
        parentBody->setIsSleeping(false);
        childBody->setIsSleeping(false);



        const Vector3& parentPlannedPos = worldPositions[g.parent];
        const Vector3& childPlannedPos = worldPositions[i];

        rp3d::Vector3 parentPos(parentPlannedPos.x, parentPlannedPos.y, parentPlannedPos.z);
        rp3d::Vector3 childPos(childPlannedPos.x, childPlannedPos.y, childPlannedPos.z);



        rp3d::Transform parentTr = parentBody->getTransform();
        parentTr.setPosition(parentPos);
        parentBody->setTransform(parentTr);

        rp3d::Transform childTr = childBody->getTransform();
        childTr.setPosition(childPos);
        childBody->setTransform(childTr);


        parentBody->setLinearVelocity(rp3d::Vector3(0,0,0));
        parentBody->setAngularVelocity(rp3d::Vector3(0,0,0));
        childBody->setLinearVelocity(rp3d::Vector3(0,0,0));
        childBody->setAngularVelocity(rp3d::Vector3(0,0,0));

        rp3d::Vector3 normalWorld;
        rp3d::Vector3 anchorWorld = computeAnchorOnParentSurface(
            genome.genes[g.parent],
            parentBody->getTransform(),
            childPos,
            normalWorld
        );

        rp3d::Vector3 n = normalWorld;

        float childRadius;
        if (g.type == ShapeType::Sphere) {
            childRadius = g.size * 0.5f;
        } else {

            rp3d::Vector3 absN(std::abs(n.x), std::abs(n.y), std::abs(n.z));
            childRadius =
                absN.x * g.extents.x +
                absN.y * g.extents.y +
                absN.z * g.extents.z;
        }



        rp3d::Vector3 expectedChildPos = anchorWorld + n * childRadius;
        rp3d::Vector3 currentChildPos = childBody->getTransform().getPosition();
        rp3d::Vector3 posDiff = expectedChildPos - currentChildPos;


        if (posDiff.lengthSquare() > rp3d::decimal(1e-6)) {
            rp3d::Transform childTr = childBody->getTransform();
            childTr.setPosition(expectedChildPos);
            childBody->setTransform(childTr);
        }


        rp3d::Vector3 anchorLocalParent = parentBody->getTransform().getInverse() * anchorWorld;
        rp3d::Vector3 anchorLocalChild = childBody->getTransform().getInverse() * anchorWorld;

        rp3d::Vector3 axis = normalWorld.cross(rp3d::Vector3(0, 1, 0));
        if (axis.lengthSquare() < rp3d::decimal(1e-8)) {
            axis = normalWorld.cross(rp3d::Vector3(0, 0, 1));
        }
        if (!isFinite(axis) || axis.lengthSquare() < rp3d::decimal(1e-8)) axis = rp3d::Vector3(1,0,0);
        else safeNormalize(axis, rp3d::Vector3(1,0,0));

        if (axis.dot(rp3d::Vector3(0, 1, 0)) < 0) axis = -axis;

        bool muscleHere = hasMuscle(genome, g.parent, i);

        rp3d::Joint* j = nullptr;

        if (!muscleHere) {


            if (g.type == ShapeType::Sphere || parentGene.type == ShapeType::Sphere) {
                rp3d::BallAndSocketJointInfo info(parentBody, childBody, anchorWorld);
                info.isCollisionEnabled = false;
                j = app.physicsWorld()->createJoint(info);
            } else {

                rp3d::FixedJointInfo info(parentBody, childBody, anchorWorld);
                info.isCollisionEnabled = false;
                j = app.physicsWorld()->createJoint(info);
            }
        } else {

            if (axis.lengthSquare() < rp3d::decimal(1e-12)) {
                axis = rp3d::Vector3(0, 0, 1);
            }


            rp3d::HingeJointInfo info(parentBody, childBody, anchorWorld, axis);
            info.isCollisionEnabled = false;
            info.isMotorEnabled = false;
            info.isLimitEnabled = true;
            info.minAngleLimit = -0.6f;
            info.maxAngleLimit =  0.6f;

            j = app.physicsWorld()->createJoint(info);


            Muscle muscle;
            muscle.joint = static_cast<rp3d::HingeJoint*>(j);
            muscle.body1 = parentBody;
            muscle.body2 = childBody;
            muscle.anchorLocal1 = anchorLocalParent;
            muscle.anchorLocal2 = anchorLocalChild;



            rp3d::Vector3 parentPos = parentBody->getTransform().getPosition();
            rp3d::Vector3 childPos = childBody->getTransform().getPosition();
            rp3d::Vector3 diff = childPos - parentPos;
            float distance = diff.length();


            rp3d::Vector3 anchor1World = parentBody->getTransform() * anchorLocalParent;
            rp3d::Vector3 anchor2World = childBody->getTransform() * anchorLocalChild;
            rp3d::Vector3 anchorDiff = anchor2World - anchor1World;
            float anchorDistance = anchorDiff.length();


            muscle.restLength = std::max(distance, anchorDistance);


            if (muscle.restLength < 0.1f || muscle.restLength == 0.0f) {

                float parentRadius = (parentGene.type == ShapeType::Sphere) ?
                    parentGene.size * 0.5f :
                    std::max({parentGene.extents.x, parentGene.extents.y, parentGene.extents.z});
                float childRadius = (childGene.type == ShapeType::Sphere) ?
                    childGene.size * 0.5f :
                    std::max({childGene.extents.x, childGene.extents.y, childGene.extents.z});
                muscle.restLength = (parentRadius + childRadius) * 1.5f;


                if (muscle.restLength < 0.1f || muscle.restLength == 0.0f) {
                    muscle.restLength = 0.1f;
                }
            }



            if (muscle.restLength > 0.0f) {
                muscle.minLength = muscle.restLength * 0.6f;
                muscle.maxLength = muscle.restLength * 1.3f;
            } else {

                muscle.restLength = 0.1f;
                muscle.minLength = 0.06f;
                muscle.maxLength = 0.13f;
            }

            muscle.currentLength = muscle.restLength;
            muscle.targetLength = 0.5f;
            muscle.maxForce = 40.0f;
            muscle.contractionSpeed = 1.5f;

            world.muscles_.push_back(muscle);
        }

        parentBody->setLinearVelocity({0,0,0});
        parentBody->setAngularVelocity({0,0,0});
        childBody->setLinearVelocity({0,0,0});
        childBody->setAngularVelocity({0,0,0});


        world.joints_.push_back(j);


        world.jointDebug_.push_back(
            BaseWorld::JointDebugVisual{ parentBody, childBody, anchorLocalParent, anchorLocalChild, muscleHere }
        );

    }

    return creature;
}

#include "CreatureBuilder.h"
#include "../object/BoxObject.h"
#include "../object/SphereObject.h"
#include <cassert>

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

    for (int i = 0; i < n; ++i) {
        const Gene& g = genome.genes[i];

        if (g.parent == -1) {
            // ROOT
            worldPositions[i] = position;
        } else {
            const Vector3& parentPos = worldPositions[g.parent];
            worldPositions[i] = {
                parentPos.x + g.offset.x,
                parentPos.y + g.offset.y,
                parentPos.z + g.offset.z
            };
        }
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
                g.sides[0], g.sides[1], g.sides[2],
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

        if (g.parent == -1) {
            creature.rootIndex = index;
        }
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

        rp3d::Vector3 anchor =
            (parentBody->getTransform().getPosition() +
             childBody->getTransform().getPosition()) * 0.5f;

        rp3d::FixedJointInfo info(
            parentBody,
            childBody,
            anchor
        );

        app.physicsWorld()->createJoint(info);
    }

    return creature;
}

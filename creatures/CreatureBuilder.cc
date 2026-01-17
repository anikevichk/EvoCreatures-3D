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

    for (int i = 0; i < n; ++i) {
        const Gene& g = genome.genes[i];

        Vector3 worldPos = position;
        if (g.parent >= 0) {
            worldPos.x += g.offset.x;
            worldPos.y += g.offset.y;
            worldPos.z += g.offset.z;
        }

        BaseObject* created = nullptr;

        if (g.type == ShapeType::Cube) {
            auto& obj = om->create<BoxObject>(
                app.physics(),
                app.physicsWorld(),
                g.extents,
                g.mass,
                rp3d::Vector3(worldPos.x, worldPos.y, worldPos.z),
                g.size, g.size, g.size,
                RED
            );
            created = &obj;
        } else {
            auto& obj = om->create<SphereObject>(
                app.physics(),
                app.physicsWorld(),
                g.size,
                g.mass,
                rp3d::Vector3(worldPos.x, worldPos.y, worldPos.z),
                BLUE
            );
            created = &obj;
        }

        int index = static_cast<int>(om->getObjects().size()) - 1;
        creature.objectIndices[i] = index;

        if (g.parent == -1) {
            creature.rootIndex = index;
        }
    }

    // no joints yet, should be implemented


    return creature;
}

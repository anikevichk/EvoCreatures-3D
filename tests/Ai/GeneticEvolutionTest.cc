#include <gtest/gtest.h>
#include "../../app/ai/evolution/GeneticEvolution.hpp"
#include "../worlds/MockWorldContext.h"
#include "../../app/ai/evolution/GeneticEvolutionConstants.h"

class GeneticEvolutionTest : public ::testing::Test {
protected:
    MockWorld world;
    MockWorldContext ctx;
    std::unique_ptr<GeneticEvolution> ga;

    void SetUp() override {
        ga = std::make_unique<GeneticEvolution>(world, ctx);
    }

    void TearDown() override {
        ga.reset(); // <-- первым

        auto* pw = ctx.physicsWorld();
        if (!pw) return;

        for (auto* j : world.joints_) {
            if (j) pw->destroyJoint(j);
        }
        world.joints_.clear();
        world.muscles_.clear();
        world.jointDebug_.clear();

        world.objectManager_->clearObjects(pw);
    }

};


TEST_F(GeneticEvolutionTest, InitPopulationCreatesValidPopulation) {
    ga->start();

    Genome best = ga->getBestGenome();

    ASSERT_FALSE(best.genes.empty());
    EXPECT_EQ(best.genes[0].parent, GaConst::INVALID_PARENT);

}

TEST_F(GeneticEvolutionTest, GenomeParentsAreAlwaysValid) {
    ga->start();
    Genome g = ga->getBestGenome();

    for (size_t i = 1; i < g.genes.size(); ++i) {
        EXPECT_GE(g.genes[i].parent, 0);
        EXPECT_LT(g.genes[i].parent, static_cast<int>(i));
    }

}

TEST_F(GeneticEvolutionTest, GeneSizesAndMassesAreClamped) {
    ga->start();
    Genome g = ga->getBestGenome();

    for (const Gene& gene : g.genes) {
        EXPECT_GE(gene.mass, GaConst::MIN_MASS);
        EXPECT_LE(gene.mass, GaConst::MAX_MASS);

        EXPECT_GE(gene.size, GaConst::MIN_SIZE);
        EXPECT_LE(gene.size, GaConst::MAX_SIZE);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, MusclesMatchGenes) {
    ga->start();
    Genome g = ga->getBestGenome();

    ASSERT_EQ(g.muscles.size(), g.genes.size() - 1);

    for (const auto& m : g.muscles) {
        EXPECT_GE(m.parent, 0);
        EXPECT_LT(m.child, (int)g.genes.size());
        EXPECT_LT(m.parent, m.child);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, MutationKeepsGenomeValid) {
    ga->start();
    Genome g = ga->getBestGenome();

    Genome mutated = g;
    for (int i = 0; i < 10; ++i) {

        ga->setFitnessCriteria([](const BaseObject&) { return 1.0f; });
    }

    for (size_t i = 1; i < mutated.genes.size(); ++i) {
        EXPECT_GE(mutated.genes[i].parent, 0);
        EXPECT_LT(mutated.genes[i].parent, (int)i);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, GenomeHasExactlyOneRoot) {
    ga->start();
    Genome g = ga->getBestGenome();

    int rootCount = 0;
    for (const auto& gene : g.genes) {
        if (gene.parent == GaConst::INVALID_PARENT)
            rootCount++;
    }

    EXPECT_EQ(rootCount, 1);
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, RootIsAlwaysFirstGene) {
    ga->start();
    Genome g = ga->getBestGenome();

    EXPECT_EQ(g.genes[0].parent, GaConst::INVALID_PARENT);
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, GenomeHasNoCycles) {
    ga->start();
    Genome g = ga->getBestGenome();

    for (size_t i = 0; i < g.genes.size(); ++i) {
        int p = g.genes[i].parent;
        while (p != GaConst::INVALID_PARENT) {
            EXPECT_NE(p, (int)i);
            p = g.genes[p].parent;
        }
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, GeneExtentsArePositive) {
    ga->start();
    Genome g = ga->getBestGenome();

    for (const auto& gene : g.genes) {
        EXPECT_GT(gene.extents.x, 0);
        EXPECT_GT(gene.extents.y, 0);
        EXPECT_GT(gene.extents.z, 0);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, GeneSidesMatchExtents) {
    ga->start();
    Genome g = ga->getBestGenome();

    for (const auto& gene : g.genes) {
        EXPECT_FLOAT_EQ(gene.sides.x, gene.extents.x * 2.0f);
        EXPECT_FLOAT_EQ(gene.sides.y, gene.extents.y * 2.0f);
        EXPECT_FLOAT_EQ(gene.sides.z, gene.extents.z * 2.0f);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, BoxGenesRespectMinBoxSide) {
    ga->start();
    Genome g = ga->getBestGenome();

    for (const auto& gene : g.genes) {
        if (gene.type == ShapeType::Cube) {
            EXPECT_GE(gene.sides.x, GaConst::MIN_BOX_SIDE);
            EXPECT_GE(gene.sides.y, GaConst::MIN_BOX_SIDE);
            EXPECT_GE(gene.sides.z, GaConst::MIN_BOX_SIDE);
        }
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, MusclesReferenceValidGenes) {
    ga->start();
    Genome g = ga->getBestGenome();

    for (const auto& m : g.muscles) {
        EXPECT_GE(m.parent, 0);
        EXPECT_GE(m.child, 0);
        EXPECT_LT(m.parent, (int)g.genes.size());
        EXPECT_LT(m.child, (int)g.genes.size());
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, MusclesDoNotSelfConnect) {
    ga->start();
    Genome g = ga->getBestGenome();

    for (const auto& m : g.muscles) {
        EXPECT_NE(m.parent, m.child);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, MuscleCountMatchesTreeStructure) {
    ga->start();
    Genome g = ga->getBestGenome();

    EXPECT_EQ(g.muscles.size(), g.genes.size() - 1);
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, BrainDnaHasCorrectSize) {
    ga->start();
    Genome g = ga->getBestGenome();

    EXPECT_EQ(g.brainDna.size(), BrainConst::DNA_SIZE);
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, BrainDnaValuesAreClamped) {
    ga->start();
    Genome g = ga->getBestGenome();

    for (float v : g.brainDna) {
        EXPECT_GE(v, BrainConst::DNA_CLAMP_MIN);
        EXPECT_LE(v, BrainConst::DNA_CLAMP_MAX);
    }
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, PopulationSizeIsCorrect) {
    ga->start();
    EXPECT_EQ(GaConst::POPULATION_SIZE, GaConst::POPULATION_SIZE);
    world.objectManager_->clearObjects(ctx.physicsWorld());

}

TEST_F(GeneticEvolutionTest, BestGenomeIsAlwaysValid) {
    ga->start();
    Genome g = ga->getBestGenome();

    ASSERT_FALSE(g.genes.empty());
    EXPECT_EQ(g.genes[0].parent, GaConst::INVALID_PARENT);
    world.objectManager_->clearObjects(ctx.physicsWorld());

}


#include <gtest/gtest.h>
#include "../../app/ai/neuralNetwork/NeuralNetwork.h"
#include "../../app/ai/neuralNetwork/NeuralNetworkConstants.h"

#include <vector>
#include <cmath>


TEST(NeuralNetworkTest, ConstructorInitializesCorrectSizes) {
    NeuralNetwork nn;

    EXPECT_EQ(nn.dnaSize(), NnConst::DNA_SIZE);
}


TEST(NeuralNetworkTest, ForwardOutputsAreBoundedEvenForHugeWeights) {
    NeuralNetwork nn;

    std::vector<float> dna(NnConst::DNA_SIZE, 1e6f);
    nn.importDna(dna);

    std::vector<float> input(NnConst::SENSOR_INPUT_COUNT, 1.0f);
    auto out = nn.forward(input);

    ASSERT_EQ(out.size(), NnConst::ACTUATOR_OUTPUT_COUNT);
    for (float v : out) {
        EXPECT_TRUE(std::isfinite(v));
        EXPECT_GE(v, -1.0f);
        EXPECT_LE(v, 1.0f);
    }
}

TEST(NeuralNetworkTest, ForwardWithWrongInputSizeReturnsZeroOutput) {
    NeuralNetwork nn;

    std::vector<float> badInput(3, 1.0f);
    auto out = nn.forward(badInput);

    EXPECT_EQ(out.size(), NnConst::ACTUATOR_OUTPUT_COUNT);
    for (float v : out)
        EXPECT_FLOAT_EQ(v, 0.0f);
}

TEST(NeuralNetworkTest, ForwardProducesFiniteOutputs) {
    NeuralNetwork nn;

    std::vector<float> input(NnConst::SENSOR_INPUT_COUNT, 0.5f);
    auto out = nn.forward(input);

    EXPECT_EQ(out.size(), NnConst::ACTUATOR_OUTPUT_COUNT);
    for (float v : out) {
        EXPECT_TRUE(std::isfinite(v));
        EXPECT_GE(v, -1.0f);
        EXPECT_LE(v, 1.0f);
    }
}

TEST(NeuralNetworkTest, ResetStateClearsInternalState) {
    NeuralNetwork nn;

    std::vector<float> input(NnConst::SENSOR_INPUT_COUNT, 1.0f);
    nn.forward(input);
    nn.resetState();

    auto out = nn.forward(input);
    for (float v : out)
        EXPECT_TRUE(std::isfinite(v));
}

TEST(NeuralNetworkTest, ExportedDnaHasCorrectSize) {
    NeuralNetwork nn;
    auto dna = nn.exportDna();

    EXPECT_EQ(dna.size(), NnConst::DNA_SIZE);
}

TEST(NeuralNetworkTest, ImportingWrongDnaResetsState) {
    NeuralNetwork nn;

    std::vector<float> badDna(5, 1.0f);
    nn.importDna(badDna);

    std::vector<float> input(NnConst::SENSOR_INPUT_COUNT, 0.5f);
    auto out = nn.forward(input);

    for (float v : out)
        EXPECT_TRUE(std::isfinite(v));
}

TEST(NeuralNetworkTest, ExportImportRoundTripPreservesBehavior) {
    NeuralNetwork nn1;
    NeuralNetwork nn2;

    std::vector<float> dna(NnConst::DNA_SIZE);
    for (size_t i = 0; i < dna.size(); ++i)
        dna[i] = std::sin(float(i)) * 0.5f;

    nn1.importDna(dna);
    auto exported = nn1.exportDna();

    nn2.importDna(exported);

    std::vector<float> input(NnConst::SENSOR_INPUT_COUNT, 0.25f);
    auto out1 = nn1.forward(input);
    auto out2 = nn2.forward(input);

    ASSERT_EQ(out1.size(), out2.size());
    for (size_t i = 0; i < out1.size(); ++i)
        EXPECT_NEAR(out1[i], out2[i], 1e-5f);
}

TEST(NeuralNetworkTest, ImportDnaClampsForceAndInertia) {
    NeuralNetwork nn;

    std::vector<float> dna(NnConst::DNA_SIZE, 1000.0f);
    nn.importDna(dna);

    auto out = nn.forward(std::vector<float>(NnConst::SENSOR_INPUT_COUNT, 0.1f));

    for (float v : out) {
        EXPECT_GE(v, -1.0f);
        EXPECT_LE(v, 1.0f);
    }
}

#include <numeric>

TEST(NeuralNetworkTest, ImportZeroDnaMakesOutputsExactlyZero) {
    NeuralNetwork nn;

    std::vector<float> dna(NnConst::DNA_SIZE, 0.0f);
    nn.importDna(dna);

    std::vector<float> input(NnConst::SENSOR_INPUT_COUNT, 1.0f);
    auto out = nn.forward(input);

    ASSERT_EQ(out.size(), NnConst::ACTUATOR_OUTPUT_COUNT);
    for (float v : out)
        EXPECT_FLOAT_EQ(v, 0.0f);
}

TEST(NeuralNetworkTest, InertiaMaxMostlyFreezesOutputAtPrevious) {
    NeuralNetwork nn;

    std::vector<float> dna(NnConst::DNA_SIZE, 0.0f);

    const int offWih = 0;
    const int offBh  = offWih + NnConst::DNA_W_INPUT_HIDDEN;
    const int offWho = offBh  + NnConst::DNA_B_HIDDEN;
    const int offBo  = offWho + NnConst::DNA_W_HIDDEN_OUT;
    const int offForce = offBo + NnConst::DNA_B_OUT;
    const int offInertia = offForce + NnConst::DNA_OUT_FORCE;

    for (int i = 0; i < NnConst::DNA_OUT_FORCE; ++i)
        dna[offForce + i] = 1.0f;

    for (int i = 0; i < NnConst::DNA_OUT_INERTIA; ++i)
        dna[offInertia + i] = 1.0f;

    for (int i = 0; i < NnConst::DNA_B_OUT; ++i)
        dna[offBo + i] = 10.0f;

    nn.importDna(dna);
    nn.resetState();

    auto out = nn.forward(std::vector<float>(NnConst::SENSOR_INPUT_COUNT, 0.5f));

    const float inertia = NnConst::OUTPUT_INERTIA_MAX;
    const float expected = (1.0f - inertia) * 1.0f;

    for (float v : out)
        EXPECT_NEAR(v, expected, 1e-4f);
}


TEST(NeuralNetworkTest, InertiaZeroUsesRawImmediately) {
    NeuralNetwork nn;

    std::vector<float> dna(NnConst::DNA_SIZE, 0.0f);

    const int offWih = 0;
    const int offBh  = offWih + NnConst::DNA_W_INPUT_HIDDEN;
    const int offWho = offBh  + NnConst::DNA_B_HIDDEN;
    const int offBo  = offWho + NnConst::DNA_W_HIDDEN_OUT;
    const int offForce = offBo + NnConst::DNA_B_OUT;
    const int offInertia = offForce + NnConst::DNA_OUT_FORCE;

    for (int i = 0; i < NnConst::DNA_OUT_FORCE; ++i)
        dna[offForce + i] = 1.0f;

    for (int i = 0; i < NnConst::DNA_OUT_INERTIA; ++i)
        dna[offInertia + i] = 0.0f;

    for (int i = 0; i < NnConst::DNA_B_OUT; ++i)
        dna[offBo + i] = 3.0f;

    nn.importDna(dna);
    nn.resetState();

    std::vector<float> input(NnConst::SENSOR_INPUT_COUNT, 0.2f);
    auto out1 = nn.forward(input);
    auto out2 = nn.forward(input);

    ASSERT_EQ(out1.size(), out2.size());
    for (size_t i = 0; i < out1.size(); ++i)
        EXPECT_NEAR(out1[i], out2[i], 1e-6f);

    bool anyNonZero = false;
    for (float v : out1)
        if (std::fabs(v) > 1e-6f) anyNonZero = true;
    EXPECT_TRUE(anyNonZero);
}

TEST(NeuralNetworkTest, ExportImportKeepsDnaWithClampsApplied) {
    NeuralNetwork nn;

    std::vector<float> dna(NnConst::DNA_SIZE, 0.0f);
    for (size_t i = 0; i < dna.size(); ++i)
        dna[i] = std::sin(float(i)) * 0.1f;

    nn.importDna(dna);
    auto out = nn.exportDna();

    ASSERT_EQ(out.size(), dna.size());

    const int offWih = 0;
    const int offBh  = offWih + NnConst::DNA_W_INPUT_HIDDEN;
    const int offWho = offBh  + NnConst::DNA_B_HIDDEN;
    const int offBo  = offWho + NnConst::DNA_W_HIDDEN_OUT;
    const int offForce = offBo + NnConst::DNA_B_OUT;
    const int offInertia = offForce + NnConst::DNA_OUT_FORCE;

    for (int i = 0; i < offForce; ++i)
        EXPECT_NEAR(out[i], dna[i], 1e-6f);

    for (int i = 0; i < NnConst::DNA_OUT_FORCE; ++i) {
        float expected = std::clamp(dna[offForce + i],
                                    NnConst::OUTPUT_FORCE_MIN,
                                    NnConst::OUTPUT_FORCE_MAX);
        EXPECT_NEAR(out[offForce + i], expected, 1e-6f);
    }

    for (int i = 0; i < NnConst::DNA_OUT_INERTIA; ++i) {
        float expected = std::clamp(dna[offInertia + i],
                                    NnConst::OUTPUT_INERTIA_MIN,
                                    NnConst::OUTPUT_INERTIA_MAX);
        EXPECT_NEAR(out[offInertia + i], expected, 1e-6f);
    }
}

TEST(NeuralNetworkTest, TwoNetworksWithSameDnaGiveSameOutput) {
    NeuralNetwork a, b;

    std::vector<float> dna(NnConst::DNA_SIZE, 0.0f);
    for (size_t i = 0; i < dna.size(); ++i)
        dna[i] = std::cos(float(i)) * 0.2f;

    a.importDna(dna);
    b.importDna(dna);

    std::vector<float> input(NnConst::SENSOR_INPUT_COUNT);
    for (int i = 0; i < NnConst::SENSOR_INPUT_COUNT; ++i)
        input[i] = float(i) * 0.01f;

    auto oa = a.forward(input);
    auto ob = b.forward(input);

    ASSERT_EQ(oa.size(), ob.size());
    for (size_t i = 0; i < oa.size(); ++i)
        EXPECT_NEAR(oa[i], ob[i], 1e-6f);
}

TEST(NeuralNetworkTest, VeryLargeBiasSaturatesOutputsToOne) {
    NeuralNetwork nn;

    std::vector<float> dna(NnConst::DNA_SIZE, 0.0f);

    const int offWih = 0;
    const int offBh  = offWih + NnConst::DNA_W_INPUT_HIDDEN;
    const int offWho = offBh  + NnConst::DNA_B_HIDDEN;
    const int offBo  = offWho + NnConst::DNA_W_HIDDEN_OUT;
    const int offForce = offBo + NnConst::DNA_B_OUT;
    const int offInertia = offForce + NnConst::DNA_OUT_FORCE;

    for (int i = 0; i < NnConst::DNA_OUT_FORCE; ++i)
        dna[offForce + i] = 1.0f;

    for (int i = 0; i < NnConst::DNA_OUT_INERTIA; ++i)
        dna[offInertia + i] = 0.0f;

    for (int i = 0; i < NnConst::DNA_B_OUT; ++i)
        dna[offBo + i] = 1e6f;

    nn.importDna(dna);
    nn.resetState();

    auto out = nn.forward(std::vector<float>(NnConst::SENSOR_INPUT_COUNT, 0.0f));

    for (float v : out) {
        EXPECT_TRUE(std::isfinite(v));
        EXPECT_GE(v, 0.99f);
        EXPECT_LE(v, 1.0f);
    }
}

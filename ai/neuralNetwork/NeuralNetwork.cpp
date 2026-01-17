#include <cmath>
#include "NeuralNetwork.h"
#include "NeuralNetworkConstants.h"

NeuralNetwork::NeuralNetwork() {
    weightsInputToHidden_.assign(NnConst::DNA_W_INPUT_HIDDEN, 0.0f);
    biasHidden_.assign(NnConst::DNA_B_HIDDEN, 0.0f);

    weightsHiddenToOutput_.assign(NnConst::DNA_W_HIDDEN_OUT, 0.0f);
    biasOutput_.assign(NnConst::DNA_B_OUT, 0.0f);

    outputForceScale_.assign(NnConst::ACTUATOR_OUTPUT_COUNT, 1.0f);
    outputInertia_.assign(NnConst::ACTUATOR_OUTPUT_COUNT, 0.0f);

    hiddenActivation_.assign(NnConst::HIDDEN_NEURON_COUNT, 0.0f);
    previousOutput_.assign(NnConst::ACTUATOR_OUTPUT_COUNT, 0.0f);
}

int NeuralNetwork::dnaSize() const {
    return NnConst::DNA_SIZE;
}

void NeuralNetwork::resetState() {
    std::fill(hiddenActivation_.begin(), hiddenActivation_.end(), 0.0f);
    std::fill(previousOutput_.begin(), previousOutput_.end(), 0.0f);
}

float NeuralNetwork::sigmoid(float x, float slope) {
    x = std::clamp(x * slope, -60.0f, 60.0f);
    return 1.0f / (1.0f + std::exp(-x));
}

std::vector<float> NeuralNetwork::forward(const std::vector<float>& sensorInputs) {
    std::vector<float> actuatorOutputs(NnConst::ACTUATOR_OUTPUT_COUNT, 0.0f);

    if ((int)sensorInputs.size() != NnConst::SENSOR_INPUT_COUNT)
        return actuatorOutputs;

    // ---- Hidden ----
    for (int hiddenIndex = 0; hiddenIndex < NnConst::HIDDEN_NEURON_COUNT; ++hiddenIndex) {
        float sum = biasHidden_[hiddenIndex];

        const int weightOffset = hiddenIndex * NnConst::SENSOR_INPUT_COUNT;
        for (int inputIndex = 0; inputIndex < NnConst::SENSOR_INPUT_COUNT; ++inputIndex) {
            const float weightValue = weightsInputToHidden_[weightOffset + inputIndex];
            if (std::fabs(weightValue) < NnConst::CONNECTION_DISABLE_THRESHOLD) continue;
            sum += sensorInputs[inputIndex] * weightValue;
        }

        hiddenActivation_[hiddenIndex] = sigmoid(sum, NnConst::HIDDEN_SIGMOID_SLOPE);
    }

    // ---- Output ----
    for (int outputIndex = 0; outputIndex < NnConst::ACTUATOR_OUTPUT_COUNT; ++outputIndex) {
        float sum = biasOutput_[outputIndex];

        const int weightOffset = outputIndex * NnConst::HIDDEN_NEURON_COUNT;
        for (int hiddenIndex = 0; hiddenIndex < NnConst::HIDDEN_NEURON_COUNT; ++hiddenIndex) {
            const float weightValue = weightsHiddenToOutput_[weightOffset + hiddenIndex];
            if (std::fabs(weightValue) < NnConst::CONNECTION_DISABLE_THRESHOLD) continue;
            sum += hiddenActivation_[hiddenIndex] * weightValue;
        }

        // sigmoid -> [-1..1]
        float raw = sigmoid(sum, NnConst::OUTPUT_SIGMOID_SLOPE);
        raw = 2.0f * raw - 1.0f;

        const float inertia = std::clamp(outputInertia_[outputIndex], NnConst::OUTPUT_INERTIA_MIN, NnConst::OUTPUT_INERTIA_MAX);
        float blended = inertia * previousOutput_[outputIndex] + (1.0f - inertia) * raw;

        const float forceScale = std::clamp(outputForceScale_[outputIndex], NnConst::OUTPUT_FORCE_MIN, NnConst::OUTPUT_FORCE_MAX);
        blended *= forceScale;

        blended = std::clamp(blended, -1.0f, 1.0f);

        actuatorOutputs[outputIndex] = blended;
        previousOutput_[outputIndex] = blended;
    }

    return actuatorOutputs;
}

std::vector<float> NeuralNetwork::exportDna() const {
    std::vector<float> dna;
    dna.reserve(NnConst::DNA_SIZE);

    dna.insert(dna.end(), weightsInputToHidden_.begin(), weightsInputToHidden_.end());
    dna.insert(dna.end(), biasHidden_.begin(), biasHidden_.end());

    dna.insert(dna.end(), weightsHiddenToOutput_.begin(), weightsHiddenToOutput_.end());
    dna.insert(dna.end(), biasOutput_.begin(), biasOutput_.end());

    dna.insert(dna.end(), outputForceScale_.begin(), outputForceScale_.end());
    dna.insert(dna.end(), outputInertia_.begin(), outputInertia_.end());

    return dna;
}

void NeuralNetwork::importDna(const std::vector<float>& dna) {
    if ((int)dna.size() != NnConst::DNA_SIZE) {
        // если GA дал мусор, не падаем
        resetState();
        return;
    }

    int offset = 0;

    std::copy(dna.begin() + offset, dna.begin() + offset + NnConst::DNA_W_INPUT_HIDDEN, weightsInputToHidden_.begin());
    offset += NnConst::DNA_W_INPUT_HIDDEN;

    std::copy(dna.begin() + offset, dna.begin() + offset + NnConst::DNA_B_HIDDEN, biasHidden_.begin());
    offset += NnConst::DNA_B_HIDDEN;

    std::copy(dna.begin() + offset, dna.begin() + offset + NnConst::DNA_W_HIDDEN_OUT, weightsHiddenToOutput_.begin());
    offset += NnConst::DNA_W_HIDDEN_OUT;

    std::copy(dna.begin() + offset, dna.begin() + offset + NnConst::DNA_B_OUT, biasOutput_.begin());
    offset += NnConst::DNA_B_OUT;

    std::copy(dna.begin() + offset, dna.begin() + offset + NnConst::DNA_OUT_FORCE, outputForceScale_.begin());
    offset += NnConst::DNA_OUT_FORCE;

    std::copy(dna.begin() + offset, dna.begin() + offset + NnConst::DNA_OUT_INERTIA, outputInertia_.begin());

    for (float& v : outputForceScale_) v = std::clamp(v, NnConst::OUTPUT_FORCE_MIN, NnConst::OUTPUT_FORCE_MAX);
    for (float& v : outputInertia_)    v = std::clamp(v, NnConst::OUTPUT_INERTIA_MIN, NnConst::OUTPUT_INERTIA_MAX);
}

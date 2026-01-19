#include "NeuralNetwork.h"
#include "NeuralNetworkConstants.h"

#include <algorithm> // clamp, fill, copy
#include <cmath>     // tanh, fabs
#include <vector>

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

float NeuralNetwork::tanhAct(float x, float slope) {
    // tanh быстро насыщается, поэтому ограничиваем аргумент
    x = std::clamp(x * slope, -20.0f, 20.0f);
    return std::tanh(x); // [-1..1]
}

std::vector<float> NeuralNetwork::forward(const std::vector<float>& sensorInputs) {
    std::vector<float> actuatorOutputs(NnConst::ACTUATOR_OUTPUT_COUNT, 0.0f);

    if ((int)sensorInputs.size() != NnConst::SENSOR_INPUT_COUNT)
        return actuatorOutputs;

    // ---- Hidden ----
    for (int h = 0; h < NnConst::HIDDEN_NEURON_COUNT; ++h) {
        float sum = biasHidden_[h];

        const int wOff = h * NnConst::SENSOR_INPUT_COUNT;
        for (int i = 0; i < NnConst::SENSOR_INPUT_COUNT; ++i) {
            const float w = weightsInputToHidden_[wOff + i];
            sum += sensorInputs[i] * w;
        }

        hiddenActivation_[h] = tanhAct(sum, NnConst::HIDDEN_SIGMOID_SLOPE);
    }

    // ---- Output ----
    for (int o = 0; o < NnConst::ACTUATOR_OUTPUT_COUNT; ++o) {
        float sum = biasOutput_[o];

        const int wOff = o * NnConst::HIDDEN_NEURON_COUNT;
        for (int h = 0; h < NnConst::HIDDEN_NEURON_COUNT; ++h) {
            const float w = weightsHiddenToOutput_[wOff + h];
            sum += hiddenActivation_[h] * w;
        }

        float raw = tanhAct(sum, NnConst::OUTPUT_SIGMOID_SLOPE); // сразу [-1..1]

        const float inertia = std::clamp(outputInertia_[o],
                                         NnConst::OUTPUT_INERTIA_MIN,
                                         NnConst::OUTPUT_INERTIA_MAX);

        float blended = inertia * previousOutput_[o] + (1.0f - inertia) * raw;

        const float forceScale = std::clamp(outputForceScale_[o],
                                            NnConst::OUTPUT_FORCE_MIN,
                                            NnConst::OUTPUT_FORCE_MAX);

        blended *= forceScale;
        blended = std::clamp(blended, -1.0f, 1.0f);

        const float dead = 0.05f;                 // мёртвая зона (можно 0.0f если не надо)
        if (std::fabs(blended) < dead) blended = 0.0f;
        else blended = (blended > 0.0f) ? 1.0f : -1.0f;

        actuatorOutputs[o] = blended;
        previousOutput_[o] = blended;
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
        resetState();
        return;
    }

    int offset = 0;

    std::copy(dna.begin() + offset,
              dna.begin() + offset + NnConst::DNA_W_INPUT_HIDDEN,
              weightsInputToHidden_.begin());
    offset += NnConst::DNA_W_INPUT_HIDDEN;

    std::copy(dna.begin() + offset,
              dna.begin() + offset + NnConst::DNA_B_HIDDEN,
              biasHidden_.begin());
    offset += NnConst::DNA_B_HIDDEN;

    std::copy(dna.begin() + offset,
              dna.begin() + offset + NnConst::DNA_W_HIDDEN_OUT,
              weightsHiddenToOutput_.begin());
    offset += NnConst::DNA_W_HIDDEN_OUT;

    std::copy(dna.begin() + offset,
              dna.begin() + offset + NnConst::DNA_B_OUT,
              biasOutput_.begin());
    offset += NnConst::DNA_B_OUT;

    std::copy(dna.begin() + offset,
              dna.begin() + offset + NnConst::DNA_OUT_FORCE,
              outputForceScale_.begin());
    offset += NnConst::DNA_OUT_FORCE;

    std::copy(dna.begin() + offset,
              dna.begin() + offset + NnConst::DNA_OUT_INERTIA,
              outputInertia_.begin());

    // Подчистка параметров, чтобы сеть не “умирала” и не становилась слишком инертной
    for (float& v : outputForceScale_)
        v = std::clamp(v, NnConst::OUTPUT_FORCE_MIN, NnConst::OUTPUT_FORCE_MAX);

    for (float& v : outputInertia_)
        v = std::clamp(v, NnConst::OUTPUT_INERTIA_MIN, NnConst::OUTPUT_INERTIA_MAX);
}

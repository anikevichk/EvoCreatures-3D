#pragma once
#include <vector>
#include <algorithm>

class NeuralNetwork {
public:
    NeuralNetwork();

    std::vector<float> forward(const std::vector<float>& sensorInputs);

    // DNA для GA
    int dnaSize() const;
    std::vector<float> exportDna() const;
    void importDna(const std::vector<float>& dna);

    // чтобы сглаживание не тащилось между разными симуляциями
    void resetState();

private:
    static float sigmoid(float x, float slope);

private:
    std::vector<float> weightsInputToHidden_;
    std::vector<float> biasHidden_;

    std::vector<float> weightsHiddenToOutput_;
    std::vector<float> biasOutput_;

    std::vector<float> outputForceScale_;
    std::vector<float> outputInertia_;

    std::vector<float> hiddenActivation_;
    std::vector<float> previousOutput_;
};

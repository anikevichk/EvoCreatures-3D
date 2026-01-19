#pragma once
/*
Author: Katsyaryna Anikevich
Description: Declares the neural network functions
*/
#include <vector>

class NeuralNetwork {
public:
    NeuralNetwork();

    std::vector<float> forward(const std::vector<float>& sensorInputs);
    int dnaSize() const;
    std::vector<float> exportDna() const;
    void importDna(const std::vector<float>& dna);
    void resetState();

private:
    static float tanhAct(float x, float slope);

    std::vector<float> weightsInputToHidden_;
    std::vector<float> biasHidden_;

    std::vector<float> weightsHiddenToOutput_;
    std::vector<float> biasOutput_;

    std::vector<float> outputForceScale_;
    std::vector<float> outputInertia_;

    std::vector<float> hiddenActivation_;
    std::vector<float> previousOutput_;
};

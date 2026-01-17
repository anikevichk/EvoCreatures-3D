/*
Abstract class for future algoritjm
Katsyaryna Anikevich
*/
#ifndef NEURAL_NETWORK_INTERFACE_H
#define NEURAL_NETWORK_INTERFACE_H

#include <vector>
#include <string>

class INeuralNetwork {
public:
    virtual void initialize(int numNeurons, std::vector<std::string> neuronTypes) = 0;
    virtual void train(const std::vector<std::vector<float>>& inputs, const std::vector<float>& expectedOutputs) = 0;
    virtual float predict(const std::vector<float>& input) = 0;
    virtual void setNeuronProperties(int neuronId, float force, float inertia, float sigmoid) = 0;
    virtual ~INeuralNetwork() = default;
};

#endif // NEURAL_NETWORK_INTERFACE_H

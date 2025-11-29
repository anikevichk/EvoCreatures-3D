#ifndef NEURAL_NETWORK_INTERFACE_H
#define NEURAL_NETWORK_INTERFACE_H

#include <vector>
#include <string>

class INeuralNetwork {
public:
    virtual void Initialize(int numNeurons, std::vector<std::string> neuronTypes) = 0;
    virtual void Train(const std::vector<std::vector<float>>& inputs, const std::vector<float>& expectedOutputs) = 0;
    virtual float Predict(const std::vector<float>& input) = 0;
    virtual void SetNeuronProperties(int neuronId, float force, float inertia, float sigmoid) = 0;
    virtual ~INeuralNetwork() = default;
};

#endif // NEURAL_NETWORK_INTERFACE_H

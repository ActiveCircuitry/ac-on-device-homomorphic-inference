/*
 * Homomorphic ML Inference Engine
 * Production-ready ML model inference on encrypted data
 * 
 * Author: Zeng Han Jun
 * Company: Active Circuitry Private Ltd.
 */

#ifndef ML_INFERENCE_ENGINE_H
#define ML_INFERENCE_ENGINE_H

#include "seal_homomorphic.h"
#include <vector>
#include <string>
#include <memory>

namespace acondevicehomoinfer {
namespace ml_inference {

/**
 * Neural Network Layer Types
 */
enum class LayerType {
    CONV2D,
    DENSE,
    ACTIVATION,
    POOLING,
    FLATTEN,
    BATCH_NORM
};

/**
 * Activation Function Types
 */
enum class ActivationType {
    RELU,          // Approximated with polynomial
    SIGMOID,       // Approximated with polynomial
    TANH,          // Approximated with polynomial
    SQUARE,        // x^2 (native homomorphic)
    LINEAR         // f(x) = x (no-op)
};

/**
 * Layer Configuration
 */
struct LayerConfig {
    LayerType type;
    std::vector<int> inputShape;
    std::vector<int> outputShape;
    std::vector<double> weights;
    std::vector<double> biases;
    
    // Conv2D specific
    int kernelSize = 3;
    int stride = 1;
    int padding = 0;
    int filters = 1;
    
    // Activation specific
    ActivationType activation = ActivationType::LINEAR;
    std::vector<double> polyCoefficients;  // For polynomial approximation
    
    // Pooling specific
    int poolSize = 2;
};

/**
 * ML Model
 */
class Model {
public:
    std::string id;
    std::string name;
    std::vector<LayerConfig> layers;
    std::vector<int> inputShape;
    std::vector<int> outputShape;
    std::string contextId;
    std::string keySetId;
};

/**
 * Model Manager
 */
class ModelManager {
public:
    static ModelManager& getInstance();
    
    std::string loadModel(const std::string& modelPath, 
                          const std::string& contextId);
    std::shared_ptr<Model> getModel(const std::string& modelId);
    bool unloadModel(const std::string& modelId);
    
private:
    ModelManager() = default;
    std::map<std::string, std::shared_ptr<Model>> models_;
    std::mutex mutex_;
};

/**
 * Inference Engine
 */
class InferenceEngine {
public:
    /**
     * Run inference on encrypted input
     */
    static std::vector<uint8_t> infer(
        const std::string& modelId,
        const std::vector<uint8_t>& encryptedInput);
    
    /**
     * Individual layer operations
     */
    static std::vector<uint8_t> conv2d(
        const std::string& contextId,
        const std::string& keySetId,
        const std::vector<uint8_t>& input,
        const LayerConfig& config);
    
    static std::vector<uint8_t> dense(
        const std::string& contextId,
        const std::string& keySetId,
        const std::vector<uint8_t>& input,
        const LayerConfig& config);
    
    static std::vector<uint8_t> activation(
        const std::string& contextId,
        const std::string& keySetId,
        const std::vector<uint8_t>& input,
        const LayerConfig& config);
    
    static std::vector<uint8_t> averagePooling(
        const std::string& contextId,
        const std::string& keySetId,
        const std::vector<uint8_t>& input,
        const LayerConfig& config);
};

/**
 * Polynomial Approximation for Activations
 */
class ActivationApproximator {
public:
    // Generate polynomial coefficients for common activations
    static std::vector<double> getReLUCoefficients(int degree = 7);
    static std::vector<double> getSigmoidCoefficients(int degree = 7);
    static std::vector<double> getTanhCoefficients(int degree = 7);
    
    // Apply polynomial approximation to encrypted data
    static std::vector<uint8_t> applyPolynomial(
        const std::string& contextId,
        const std::string& keySetId,
        const std::vector<uint8_t>& input,
        const std::vector<double>& coefficients);
};

/**
 * Model Converter Utilities
 */
class ModelConverter {
public:
    /**
     * Load a simple sequential model from JSON configuration
     * Format: {"layers": [{"type": "conv2d", "filters": 32, ...}, ...]}
     */
    static std::shared_ptr<Model> loadFromJSON(
        const std::string& jsonPath,
        const std::string& contextId);
    
    /**
     * Create a simple test model for MNIST-like inputs
     */
    static std::shared_ptr<Model> createMNISTModel(
        const std::string& contextId);
};

} // namespace ml_inference
} // namespace acondevicehomoinfer

#endif // ML_INFERENCE_ENGINE_H

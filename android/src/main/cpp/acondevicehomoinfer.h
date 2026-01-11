/*
 * Active Circuitry On Device Homomorphic Inference Library
 * Native C++ Implementation
 * 
 * Author: Zeng Han Jun
 * Company: Active Circuitry Private Ltd.
 * Contact: activecircuitry@gmail.com
 */

#ifndef ACONDEVICEHOMOINFER_H
#define ACONDEVICEHOMOINFER_H

#include <jni.h>
#include <string>
#include <vector>
#include <memory>
#include <map>

// Version information
#define ACONDEVICEHOMOINFER_VERSION_MAJOR 0
#define ACONDEVICEHOMOINFER_VERSION_MINOR 1
#define ACONDEVICEHOMOINFER_VERSION_PATCH 0

namespace acondevicehomoinfer {

// ============================================================================
// Core Library Functions
// ============================================================================

/**
 * Initialize the library and allocate resources
 * @return true if initialization successful
 */
bool initialize();

/**
 * Get library version string
 * @return version in format "major.minor.patch"
 */
std::string getVersion();

/**
 * Check if device supports required cryptographic operations
 * @return true if device is supported
 */
bool isDeviceSupported();

// ============================================================================
// Groth16 zkSNARK Implementation
// ============================================================================

namespace groth16 {

struct ProvingKey {
    std::string id;
    std::vector<uint8_t> data;
};

struct VerificationKey {
    std::string id;
    std::vector<uint8_t> data;
};

struct Proof {
    std::string id;
    std::string protocol;
    std::vector<uint8_t> proofData;
    std::vector<std::string> publicInputs;
    int64_t timestamp;
    size_t sizeBytes;
};

/**
 * Setup Groth16 proving and verification keys from circuit
 * @param circuitPath Path to circuit definition file
 * @return Pair of proving key and verification key
 */
std::pair<ProvingKey, VerificationKey> setup(const std::string& circuitPath);

/**
 * Generate a Groth16 proof
 * @param provingKey The proving key from setup
 * @param publicInputs Public inputs to the circuit
 * @param privateInputs Private witness values
 * @return Generated proof
 */
Proof prove(const ProvingKey& provingKey,
            const std::vector<std::string>& publicInputs,
            const std::vector<std::string>& privateInputs);

/**
 * Verify a Groth16 proof
 * @param verificationKey The verification key from setup
 * @param proof The proof to verify
 * @param publicInputs Public inputs that should match the proof
 * @return true if proof is valid
 */
bool verify(const VerificationKey& verificationKey,
            const Proof& proof,
            const std::vector<std::string>& publicInputs);

} // namespace groth16

// ============================================================================
// PLONK zkSNARK Implementation
// ============================================================================

namespace plonk {

struct UniversalSetup {
    std::string id;
    size_t maxConstraints;
    std::vector<uint8_t> data;
};

struct Circuit {
    std::string id;
    std::string verificationKeyId;
    std::vector<uint8_t> data;
};

struct Proof {
    std::string id;
    std::string protocol;
    std::vector<uint8_t> proofData;
    std::vector<std::string> publicInputs;
    int64_t timestamp;
    size_t sizeBytes;
};

/**
 * Create universal trusted setup for PLONK
 * @param maxConstraints Maximum number of constraints
 * @return Universal setup parameters
 */
UniversalSetup universalSetup(size_t maxConstraints);

/**
 * Compile a circuit using the universal setup
 * @param setup Universal setup parameters
 * @param circuitPath Path to circuit definition
 * @return Compiled circuit with verification key
 */
Circuit compileCircuit(const UniversalSetup& setup, const std::string& circuitPath);

/**
 * Generate a PLONK proof
 * @param setup Universal setup parameters
 * @param circuit Compiled circuit
 * @param publicInputs Public inputs
 * @param privateInputs Private witness values
 * @return Generated proof
 */
Proof prove(const UniversalSetup& setup,
            const Circuit& circuit,
            const std::vector<std::string>& publicInputs,
            const std::vector<std::string>& privateInputs);

/**
 * Verify a PLONK proof
 * @param circuit Compiled circuit with verification key
 * @param proof The proof to verify
 * @param publicInputs Public inputs
 * @return true if proof is valid
 */
bool verify(const Circuit& circuit,
            const Proof& proof,
            const std::vector<std::string>& publicInputs);

} // namespace plonk

// ============================================================================
// Homomorphic Encryption
// ============================================================================

namespace homomorphic {

enum class EncryptionScheme {
    BFV,   // Brakerski-Fan-Vercauteren
    CKKS,  // Cheon-Kim-Kim-Song
    TFHE   // Torus Fully Homomorphic Encryption
};

struct KeyPair {
    std::string publicKeyId;
    std::string secretKeyId;
    std::string relinKeyId;
    std::string galoisKeyId;
};

struct EncryptedTensor {
    std::string id;
    std::vector<uint8_t> ciphertext;
    std::vector<int> shape;
    EncryptionScheme scheme;
    int noiseBudget;
    double scale;
    int64_t timestamp;
};

/**
 * Generate encryption keys
 * @param scheme Encryption scheme to use
 * @param securityLevel Security level in bits (128, 192, 256)
 * @param polyModulusDegree Polynomial modulus degree
 * @return Generated key pair
 */
KeyPair generateKeys(EncryptionScheme scheme,
                     int securityLevel = 128,
                     int polyModulusDegree = 8192);

/**
 * Encrypt a tensor
 * @param publicKeyId Public key identifier
 * @param data Data to encrypt
 * @param shape Tensor shape
 * @return Encrypted tensor
 */
EncryptedTensor encrypt(const std::string& publicKeyId,
                        const std::vector<double>& data,
                        const std::vector<int>& shape);

/**
 * Decrypt a tensor
 * @param secretKeyId Secret key identifier
 * @param encryptedTensor Encrypted tensor to decrypt
 * @return Decrypted data
 */
std::vector<double> decrypt(const std::string& secretKeyId,
                             const EncryptedTensor& encryptedTensor);

/**
 * Homomorphic addition
 */
EncryptedTensor add(const EncryptedTensor& tensor1, const EncryptedTensor& tensor2);

/**
 * Homomorphic multiplication
 */
EncryptedTensor multiply(const EncryptedTensor& tensor1,
                         const EncryptedTensor& tensor2,
                         const std::string& relinKeyId);

/**
 * Multiply by plaintext scalar
 */
EncryptedTensor multiplyPlain(const EncryptedTensor& tensor, double scalar);

/**
 * Rotate (shift) tensor elements
 */
EncryptedTensor rotate(const EncryptedTensor& tensor,
                       int steps,
                       const std::string& galoisKeyId);

/**
 * Relinearize to reduce noise
 */
EncryptedTensor relinearize(const EncryptedTensor& tensor,
                             const std::string& relinKeyId);

} // namespace homomorphic

// ============================================================================
// Homomorphic Inference
// ============================================================================

namespace inference {

struct Model {
    std::string id;
    std::string path;
    homomorphic::EncryptionScheme scheme;
    std::vector<int> inputShape;
    std::vector<int> outputShape;
};

/**
 * Load an ML model for homomorphic inference
 * @param modelPath Path to model file
 * @param scheme Encryption scheme to use
 * @return Loaded model
 */
Model loadModel(const std::string& modelPath, homomorphic::EncryptionScheme scheme);

/**
 * Perform inference on encrypted input
 * @param model Loaded model
 * @param input Encrypted input tensor
 * @param publicKeyId Public key for operations
 * @param relinKeyId Relinearization key (optional)
 * @return Encrypted output tensor
 */
homomorphic::EncryptedTensor infer(const Model& model,
                                   const homomorphic::EncryptedTensor& input,
                                   const std::string& publicKeyId,
                                   const std::string& relinKeyId = "");

/**
 * Convolution layer
 */
homomorphic::EncryptedTensor conv2d(const homomorphic::EncryptedTensor& input,
                                    const std::vector<double>& kernelWeights,
                                    const std::vector<double>& bias,
                                    int stride,
                                    const std::string& padding);

/**
 * Dense (fully connected) layer
 */
homomorphic::EncryptedTensor dense(const homomorphic::EncryptedTensor& input,
                                   const std::vector<double>& weights,
                                   const std::vector<double>& bias);

/**
 * Polynomial activation approximation
 */
homomorphic::EncryptedTensor activation(const homomorphic::EncryptedTensor& input,
                                        const std::string& activationType,
                                        const std::vector<double>& coefficients);

/**
 * Average pooling layer
 */
homomorphic::EncryptedTensor averagePooling(const homomorphic::EncryptedTensor& input,
                                            int poolSize,
                                            int stride);

} // namespace inference

} // namespace acondevicehomoinfer

#endif // ACONDEVICEHOMOINFER_H

/*
 * Microsoft SEAL Homomorphic Encryption Implementation
 * Production-ready homomorphic encryption for ML inference
 * 
 * Author: Zeng Han Jun
 * Company: Active Circuitry Private Ltd.
 * Contact: activecircuitry@gmail.com
 */

#ifndef SEAL_HOMOMORPHIC_H
#define SEAL_HOMOMORPHIC_H

#include "seal/seal.h"
#include <string>
#include <vector>
#include <memory>
#include <map>
#include <mutex>

namespace acondevicehomoinfer {
namespace seal_he {

/**
 * SEAL Context Manager
 * Manages encryption parameters and contexts
 */
class SEALContextManager {
public:
    static SEALContextManager& getInstance();
    
    std::string createContext(int polyModulusDegree, int securityLevel);
    std::shared_ptr<seal::SEALContext> getContext(const std::string& contextId);
    
private:
    SEALContextManager() = default;
    std::map<std::string, std::shared_ptr<seal::SEALContext>> contexts_;
    std::mutex mutex_;
};

/**
 * Key Manager
 * Manages public, secret, relin, and galois keys
 */
class KeyManager {
public:
    struct KeySet {
        std::shared_ptr<seal::PublicKey> publicKey;
        std::shared_ptr<seal::SecretKey> secretKey;
        std::shared_ptr<seal::RelinKeys> relinKeys;
        std::shared_ptr<seal::GaloisKeys> galoisKeys;
        std::string contextId;
    };
    
    static KeyManager& getInstance();
    
    std::string generateKeys(const std::string& contextId);
    std::shared_ptr<KeySet> getKeySet(const std::string& keySetId);
    std::string exportPublicKey(const std::string& keySetId);
    std::string importPublicKey(const std::string& keyData, const std::string& contextId);
    
private:
    KeyManager() = default;
    std::map<std::string, std::shared_ptr<KeySet>> keys_;
    std::mutex mutex_;
};

/**
 * Encryption Operations
 */
class Encryptor {
public:
    static std::vector<uint8_t> encrypt(
        const std::string& keySetId,
        const std::vector<double>& data);
    
    static std::vector<double> decrypt(
        const std::string& keySetId,
        const std::vector<uint8_t>& ciphertext);
};

/**
 * Homomorphic Operations
 */
class HomomorphicOps {
public:
    static std::vector<uint8_t> add(
        const std::string& contextId,
        const std::vector<uint8_t>& ct1,
        const std::vector<uint8_t>& ct2);
    
    static std::vector<uint8_t> multiply(
        const std::string& contextId,
        const std::string& keySetId,
        const std::vector<uint8_t>& ct1,
        const std::vector<uint8_t>& ct2);
    
    static std::vector<uint8_t> multiplyPlain(
        const std::string& contextId,
        const std::vector<uint8_t>& ct,
        double scalar);
    
    static std::vector<uint8_t> rotate(
        const std::string& contextId,
        const std::string& keySetId,
        const std::vector<uint8_t>& ct,
        int steps);
    
    static std::vector<uint8_t> relinearize(
        const std::string& contextId,
        const std::string& keySetId,
        const std::vector<uint8_t>& ct);
};

/**
 * Utility Functions
 */
std::string generateUniqueId(const std::string& prefix);
std::vector<uint8_t> serializeCiphertext(const seal::Ciphertext& ct);
seal::Ciphertext deserializeCiphertext(
    const std::vector<uint8_t>& data,
    std::shared_ptr<seal::SEALContext> context);

} // namespace seal_he
} // namespace acondevicehomoinfer

#endif // SEAL_HOMOMORPHIC_H

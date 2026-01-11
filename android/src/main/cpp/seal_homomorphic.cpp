/*
 * Microsoft SEAL Homomorphic Encryption Implementation
 * Production-ready implementation
 */

#include "seal_homomorphic.h"
#include <android/log.h>
#include <sstream>
#include <chrono>
#include <random>

#define LOG_TAG "SEAL_HE"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace acondevicehomoinfer {
namespace seal_he {

// ============================================================================
// Utility Functions
// ============================================================================

std::string generateUniqueId(const std::string& prefix) {
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()).count();
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1000, 9999);
    
    std::stringstream ss;
    ss << prefix << "_" << timestamp << "_" << dis(gen);
    return ss.str();
}

std::vector<uint8_t> serializeCiphertext(const seal::Ciphertext& ct) {
    std::ostringstream stream;
    ct.save(stream);
    std::string str = stream.str();
    return std::vector<uint8_t>(str.begin(), str.end());
}

seal::Ciphertext deserializeCiphertext(
    const std::vector<uint8_t>& data,
    std::shared_ptr<seal::SEALContext> context) {
    std::string str(data.begin(), data.end());
    std::istringstream stream(str);
    seal::Ciphertext ct;
    ct.load(*context, stream);
    return ct;
}

// ============================================================================
// SEAL Context Manager Implementation
// ============================================================================

SEALContextManager& SEALContextManager::getInstance() {
    static SEALContextManager instance;
    return instance;
}

std::string SEALContextManager::createContext(int polyModulusDegree, int securityLevel) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    LOGI("Creating SEAL context: poly_degree=%d, security=%d", 
         polyModulusDegree, securityLevel);
    
    seal::EncryptionParameters params(seal::scheme_type::ckks);
    params.set_poly_modulus_degree(polyModulusDegree);
    
    // Set coefficient modulus based on poly degree and security level
    if (polyModulusDegree == 4096) {
        params.set_coeff_modulus(seal::CoeffModulus::Create(4096, {40, 40, 40, 40}));
    } else if (polyModulusDegree == 8192) {
        params.set_coeff_modulus(seal::CoeffModulus::Create(8192, {60, 40, 40, 60}));
    } else if (polyModulusDegree == 16384) {
        params.set_coeff_modulus(seal::CoeffModulus::Create(16384, {60, 60, 60, 60, 60}));
    } else {
        params.set_coeff_modulus(seal::CoeffModulus::BFVDefault(polyModulusDegree));
    }
    
    auto context = std::make_shared<seal::SEALContext>(params);
    
    if (!context->parameters_set()) {
        LOGE("SEAL context parameters not valid!");
        return "";
    }
    
    std::string contextId = generateUniqueId("seal_ctx");
    contexts_[contextId] = context;
    
    LOGI("SEAL context created: %s", contextId.c_str());
    return contextId;
}

std::shared_ptr<seal::SEALContext> SEALContextManager::getContext(const std::string& contextId) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = contexts_.find(contextId);
    if (it != contexts_.end()) {
        return it->second;
    }
    return nullptr;
}

// ============================================================================
// Key Manager Implementation
// ============================================================================

KeyManager& KeyManager::getInstance() {
    static KeyManager instance;
    return instance;
}

std::string KeyManager::generateKeys(const std::string& contextId) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    LOGI("Generating keys for context: %s", contextId.c_str());
    
    auto context = SEALContextManager::getInstance().getContext(contextId);
    if (!context) {
        LOGE("Invalid context ID");
        return "";
    }
    
    seal::KeyGenerator keygen(*context);
    
    auto keySet = std::make_shared<KeySet>();
    keySet->contextId = contextId;
    keySet->publicKey = std::make_shared<seal::PublicKey>(keygen.create_public_key());
    keySet->secretKey = std::make_shared<seal::SecretKey>(keygen.secret_key());
    keySet->relinKeys = std::make_shared<seal::RelinKeys>(keygen.create_relin_keys());
    keySet->galoisKeys = std::make_shared<seal::GaloisKeys>(keygen.create_galois_keys());
    
    std::string keySetId = generateUniqueId("seal_keyset");
    keys_[keySetId] = keySet;
    
    LOGI("Keys generated: %s", keySetId.c_str());
    return keySetId;
}

std::shared_ptr<KeyManager::KeySet> KeyManager::getKeySet(const std::string& keySetId) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = keys_.find(keySetId);
    if (it != keys_.end()) {
        return it->second;
    }
    return nullptr;
}

std::string KeyManager::exportPublicKey(const std::string& keySetId) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto keySet = getKeySet(keySetId);
    if (!keySet || !keySet->publicKey) {
        return "";
    }
    
    std::ostringstream stream;
    keySet->publicKey->save(stream);
    return stream.str();
}

std::string KeyManager::importPublicKey(const std::string& keyData, const std::string& contextId) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto context = SEALContextManager::getInstance().getContext(contextId);
    if (!context) {
        return "";
    }
    
    auto keySet = std::make_shared<KeySet>();
    keySet->contextId = contextId;
    keySet->publicKey = std::make_shared<seal::PublicKey>();
    
    std::istringstream stream(keyData);
    keySet->publicKey->load(*context, stream);
    
    std::string keySetId = generateUniqueId("seal_keyset_imported");
    keys_[keySetId] = keySet;
    
    return keySetId;
}

// ============================================================================
// Encryptor Implementation
// ============================================================================

std::vector<uint8_t> Encryptor::encrypt(
    const std::string& keySetId,
    const std::vector<double>& data) {
    
    LOGI("Encrypting data: %zu elements", data.size());
    
    auto keySet = KeyManager::getInstance().getKeySet(keySetId);
    if (!keySet) {
        LOGE("Invalid key set ID");
        return {};
    }
    
    auto context = SEALContextManager::getInstance().getContext(keySet->contextId);
    if (!context) {
        LOGE("Invalid context");
        return {};
    }
    
    seal::CKKSEncoder encoder(*context);
    seal::Encryptor encryptor(*context, *keySet->publicKey);
    
    // Encode and encrypt
    seal::Plaintext plain;
    double scale = std::pow(2.0, 40);
    encoder.encode(data, scale, plain);
    
    seal::Ciphertext ciphertext;
    encryptor.encrypt(plain, ciphertext);
    
    LOGI("Encryption successful");
    return serializeCiphertext(ciphertext);
}

std::vector<double> Encryptor::decrypt(
    const std::string& keySetId,
    const std::vector<uint8_t>& ciphertext) {
    
    LOGI("Decrypting data");
    
    auto keySet = KeyManager::getInstance().getKeySet(keySetId);
    if (!keySet || !keySet->secretKey) {
        LOGE("Invalid key set ID or missing secret key");
        return {};
    }
    
    auto context = SEALContextManager::getInstance().getContext(keySet->contextId);
    if (!context) {
        LOGE("Invalid context");
        return {};
    }
    
    seal::Decryptor decryptor(*context, *keySet->secretKey);
    seal::CKKSEncoder encoder(*context);
    
    // Deserialize and decrypt
    seal::Ciphertext ct = deserializeCiphertext(ciphertext, context);
    seal::Plaintext plain;
    decryptor.decrypt(ct, plain);
    
    std::vector<double> result;
    encoder.decode(plain, result);
    
    LOGI("Decryption successful: %zu elements", result.size());
    return result;
}

// ============================================================================
// Homomorphic Operations Implementation
// ============================================================================

std::vector<uint8_t> HomomorphicOps::add(
    const std::string& contextId,
    const std::vector<uint8_t>& ct1,
    const std::vector<uint8_t>& ct2) {
    
    LOGI("Homomorphic addition");
    
    auto context = SEALContextManager::getInstance().getContext(contextId);
    if (!context) {
        LOGE("Invalid context");
        return {};
    }
    
    seal::Evaluator evaluator(*context);
    
    seal::Ciphertext cipher1 = deserializeCiphertext(ct1, context);
    seal::Ciphertext cipher2 = deserializeCiphertext(ct2, context);
    seal::Ciphertext result;
    
    evaluator.add(cipher1, cipher2, result);
    
    LOGI("Addition successful");
    return serializeCiphertext(result);
}

std::vector<uint8_t> HomomorphicOps::multiply(
    const std::string& contextId,
    const std::string& keySetId,
    const std::vector<uint8_t>& ct1,
    const std::vector<uint8_t>& ct2) {
    
    LOGI("Homomorphic multiplication");
    
    auto context = SEALContextManager::getInstance().getContext(contextId);
    auto keySet = KeyManager::getInstance().getKeySet(keySetId);
    if (!context || !keySet) {
        LOGE("Invalid context or key set");
        return {};
    }
    
    seal::Evaluator evaluator(*context);
    
    seal::Ciphertext cipher1 = deserializeCiphertext(ct1, context);
    seal::Ciphertext cipher2 = deserializeCiphertext(ct2, context);
    seal::Ciphertext result;
    
    evaluator.multiply(cipher1, cipher2, result);
    evaluator.relinearize_inplace(result, *keySet->relinKeys);
    evaluator.rescale_to_next_inplace(result);
    
    LOGI("Multiplication successful");
    return serializeCiphertext(result);
}

std::vector<uint8_t> HomomorphicOps::multiplyPlain(
    const std::string& contextId,
    const std::vector<uint8_t>& ct,
    double scalar) {
    
    LOGI("Plain multiplication: scalar=%f", scalar);
    
    auto context = SEALContextManager::getInstance().getContext(contextId);
    if (!context) {
        LOGE("Invalid context");
        return {};
    }
    
    seal::Evaluator evaluator(*context);
    seal::CKKSEncoder encoder(*context);
    
    seal::Ciphertext cipher = deserializeCiphertext(ct, context);
    seal::Plaintext plain;
    encoder.encode(scalar, cipher.parms_id(), cipher.scale(), plain);
    
    seal::Ciphertext result;
    evaluator.multiply_plain(cipher, plain, result);
    evaluator.rescale_to_next_inplace(result);
    
    LOGI("Plain multiplication successful");
    return serializeCiphertext(result);
}

std::vector<uint8_t> HomomorphicOps::rotate(
    const std::string& contextId,
    const std::string& keySetId,
    const std::vector<uint8_t>& ct,
    int steps) {
    
    LOGI("Rotation: steps=%d", steps);
    
    auto context = SEALContextManager::getInstance().getContext(contextId);
    auto keySet = KeyManager::getInstance().getKeySet(keySetId);
    if (!context || !keySet) {
        LOGE("Invalid context or key set");
        return {};
    }
    
    seal::Evaluator evaluator(*context);
    seal::Ciphertext cipher = deserializeCiphertext(ct, context);
    seal::Ciphertext result;
    
    evaluator.rotate_vector(cipher, steps, *keySet->galoisKeys, result);
    
    LOGI("Rotation successful");
    return serializeCiphertext(result);
}

std::vector<uint8_t> HomomorphicOps::relinearize(
    const std::string& contextId,
    const std::string& keySetId,
    const std::vector<uint8_t>& ct) {
    
    LOGI("Relinearization");
    
    auto context = SEALContextManager::getInstance().getContext(contextId);
    auto keySet = KeyManager::getInstance().getKeySet(keySetId);
    if (!context || !keySet) {
        LOGE("Invalid context or key set");
        return {};
    }
    
    seal::Evaluator evaluator(*context);
    seal::Ciphertext cipher = deserializeCiphertext(ct, context);
    seal::Ciphertext result;
    
    evaluator.relinearize(cipher, *keySet->relinKeys, result);
    
    LOGI("Relinearization successful");
    return serializeCiphertext(result);
}

} // namespace seal_he
} // namespace acondevicehomoinfer

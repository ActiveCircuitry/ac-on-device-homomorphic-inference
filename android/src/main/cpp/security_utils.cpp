/*
 * Input Validation and Security Utilities Implementation
 */

#include "security_utils.h"
#include <android/log.h>
#include <algorithm>
#include <fstream>
#include <sys/stat.h>

#define LOG_TAG "Security"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

namespace acondevicehomoinfer {
namespace security {

// ============================================================================
// Path Validator Implementation
// ============================================================================

bool PathValidator::isValidPath(const std::string& path, 
                                const std::vector<std::string>& allowedExtensions) {
    // Check for path traversal
    if (path.find("..") != std::string::npos) {
        LOGE("Path traversal attempt detected: %s", path.c_str());
        return false;
    }
    
    // Check for null bytes
    if (path.find('\0') != std::string::npos) {
        LOGE("Null byte in path detected");
        return false;
    }
    
    // Check length
    if (path.empty() || path.length() > 4096) {
        LOGE("Invalid path length: %zu", path.length());
        return false;
    }
    
    // Check extension if specified
    if (!allowedExtensions.empty()) {
        bool validExtension = false;
        for (const auto& ext : allowedExtensions) {
            if (path.length() >= ext.length() &&
                path.compare(path.length() - ext.length(), ext.length(), ext) == 0) {
                validExtension = true;
                break;
            }
        }
        if (!validExtension) {
            LOGE("Invalid file extension: %s", path.c_str());
            return false;
        }
    }
    
    return true;
}

std::string PathValidator::sanitizePath(const std::string& path) {
    std::string sanitized = path;
    
    // Remove path traversal attempts
    size_t pos = 0;
    while ((pos = sanitized.find("../", pos)) != std::string::npos) {
        sanitized.erase(pos, 3);
    }
    while ((pos = sanitized.find("..\\", pos)) != std::string::npos) {
        sanitized.erase(pos, 3);
    }
    
    // Remove null bytes
    sanitized.erase(std::remove(sanitized.begin(), sanitized.end(), '\0'), 
                   sanitized.end());
    
    return sanitized;
}

bool PathValidator::isWithinAllowedDirectory(const std::string& path, 
                                             const std::string& allowedDir) {
    // Simple prefix check - in production, use realpath() for absolute paths
    return path.find(allowedDir) == 0;
}

// ============================================================================
// Bounds Checker Implementation
// ============================================================================

bool BoundsChecker::isValidTensorShape(const std::vector<int>& shape) {
    if (shape.empty() || shape.size() > MAX_TENSOR_DIMENSIONS) {
        LOGE("Invalid tensor dimensions: %zu", shape.size());
        return false;
    }
    
    size_t totalSize = 1;
    for (int dim : shape) {
        if (dim <= 0 || dim > 100000) {
            LOGE("Invalid dimension value: %d", dim);
            return false;
        }
        totalSize *= dim;
        if (totalSize > MAX_TENSOR_SIZE / sizeof(double)) {
            LOGE("Tensor too large: %zu elements", totalSize);
            return false;
        }
    }
    
    return true;
}

bool BoundsChecker::isValidDataSize(size_t size, size_t maxSize) {
    if (size == 0 || size > maxSize) {
        LOGE("Invalid data size: %zu (max: %zu)", size, maxSize);
        return false;
    }
    return true;
}

bool BoundsChecker::isValidPolyDegree(int degree) {
    // Must be power of 2 and within reasonable range
    if (degree < 1024 || degree > MAX_POLY_DEGREE) {
        LOGE("Polynomial degree out of range: %d", degree);
        return false;
    }
    
    // Check if power of 2
    if ((degree & (degree - 1)) != 0) {
        LOGE("Polynomial degree must be power of 2: %d", degree);
        return false;
    }
    
    return true;
}

size_t BoundsChecker::calculateTensorSize(const std::vector<int>& shape) {
    size_t size = 1;
    for (int dim : shape) {
        size *= dim;
    }
    return size;
}

// ============================================================================
// Rate Limiter Implementation
// ============================================================================

RateLimiter& RateLimiter::getInstance() {
    static RateLimiter instance;
    return instance;
}

RateLimiter::RateLimiter() {
    initializeDefaults();
}

void RateLimiter::initializeDefaults() {
    // Key generation: expensive, limit to 10 per minute
    setRateLimit("generateKeys", 10, 60);
    
    // Encryption: moderate, limit to 100 per minute
    setRateLimit("encrypt", 100, 60);
    
    // Inference: expensive, limit to 30 per minute
    setRateLimit("infer", 30, 60);
    
    // Model loading: very expensive, limit to 5 per minute
    setRateLimit("loadModel", 5, 60);
}

bool RateLimiter::checkOperation(const std::string& operationType) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = rateLimits_.find(operationType);
    if (it == rateLimits_.end()) {
        // No rate limit configured for this operation
        return true;
    }
    
    RateLimit& limit = it->second;
    cleanupOldTimestamps(limit);
    
    if (limit.timestamps.size() >= static_cast<size_t>(limit.maxOperations)) {
        LOGW("Rate limit exceeded for operation: %s (%zu/%d)", 
             operationType.c_str(), limit.timestamps.size(), limit.maxOperations);
        return false;
    }
    
    return true;
}

void RateLimiter::recordOperation(const std::string& operationType) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = rateLimits_.find(operationType);
    if (it == rateLimits_.end()) {
        return;
    }
    
    it->second.timestamps.push_back(std::chrono::steady_clock::now());
}

void RateLimiter::setRateLimit(const std::string& operationType, 
                               int maxOperations, 
                               int windowSeconds) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    RateLimit limit;
    limit.maxOperations = maxOperations;
    limit.windowSeconds = windowSeconds;
    rateLimits_[operationType] = limit;
    
    LOGI("Rate limit set: %s = %d ops per %d seconds", 
         operationType.c_str(), maxOperations, windowSeconds);
}

void RateLimiter::cleanupOldTimestamps(RateLimit& limit) {
    auto now = std::chrono::steady_clock::now();
    auto threshold = now - std::chrono::seconds(limit.windowSeconds);
    
    limit.timestamps.erase(
        std::remove_if(limit.timestamps.begin(), limit.timestamps.end(),
            [threshold](const std::chrono::steady_clock::time_point& t) {
                return t < threshold;
            }),
        limit.timestamps.end()
    );
}

// ============================================================================
// File Validator Implementation
// ============================================================================

bool FileValidator::isValidModelFile(const std::string& path) {
    // Check path validity
    if (!PathValidator::isValidPath(path, {".json", ".tflite", ".onnx"})) {
        return false;
    }
    
    // Check file exists and size
    struct stat statbuf;
    if (stat(path.c_str(), &statbuf) != 0) {
        LOGE("File not found or inaccessible: %s", path.c_str());
        return false;
    }
    
    if (!BoundsChecker::isValidDataSize(statbuf.st_size, 
                                        BoundsChecker::MAX_MODEL_SIZE)) {
        return false;
    }
    
    return true;
}

bool FileValidator::isValidFileSize(const std::string& path, size_t maxSize) {
    struct stat statbuf;
    if (stat(path.c_str(), &statbuf) != 0) {
        return false;
    }
    
    return statbuf.st_size > 0 && 
           static_cast<size_t>(statbuf.st_size) <= maxSize;
}

bool FileValidator::hasValidExtension(const std::string& path, 
                                     const std::vector<std::string>& allowed) {
    for (const auto& ext : allowed) {
        if (path.length() >= ext.length() &&
            path.compare(path.length() - ext.length(), ext.length(), ext) == 0) {
            return true;
        }
    }
    return false;
}

// ============================================================================
// Crypto Validator Implementation
// ============================================================================

bool CryptoValidator::isValidSecurityLevel(int securityLevel) {
    // Common security levels: 128, 192, 256 bits
    return securityLevel == 128 || securityLevel == 192 || securityLevel == 256;
}

bool CryptoValidator::isValidPolyModulus(int degree) {
    return BoundsChecker::isValidPolyDegree(degree);
}

bool CryptoValidator::providesAdequateSecurity(int polyDegree, int securityLevel) {
    // Minimum poly degrees for security levels (SEAL recommendations)
    if (securityLevel == 128 && polyDegree >= 4096) return true;
    if (securityLevel == 192 && polyDegree >= 8192) return true;
    if (securityLevel == 256 && polyDegree >= 16384) return true;
    
    LOGW("Inadequate security: poly=%d for security=%d", polyDegree, securityLevel);
    return false;
}

int CryptoValidator::getRecommendedPolyDegree(int securityLevel) {
    switch (securityLevel) {
        case 128: return 8192;   // Balanced security/performance
        case 192: return 16384;
        case 256: return 32768;
        default: return 8192;
    }
}

} // namespace security
} // namespace acondevicehomoinfer

/*
 * Input Validation and Security Utilities
 * 
 * Author: Zeng Han Jun
 * Company: Active Circuitry Private Ltd.
 */

#ifndef SECURITY_UTILS_H
#define SECURITY_UTILS_H

#include <string>
#include <vector>
#include <chrono>
#include <map>
#include <mutex>

namespace acondevicehomoinfer {
namespace security {

/**
 * Path Validation
 * Prevents path traversal attacks and validates file paths
 */
class PathValidator {
public:
    /**
     * Check if a path is safe to use
     * - No path traversal (../)
     * - Allowed extensions only
     * - Within allowed directories
     */
    static bool isValidPath(const std::string& path, 
                            const std::vector<std::string>& allowedExtensions = {});
    
    /**
     * Sanitize a path by removing dangerous components
     */
    static std::string sanitizePath(const std::string& path);
    
    /**
     * Check if path is within allowed directory
     */
    static bool isWithinAllowedDirectory(const std::string& path, 
                                         const std::string& allowedDir);
};

/**
 * Input Bounds Checking
 * Validates sizes and dimensions to prevent overflow/DoS
 */
class BoundsChecker {
public:
    // Maximum limits
    static const size_t MAX_TENSOR_SIZE = 10 * 1024 * 1024;      // 10MB
    static const size_t MAX_MODEL_SIZE = 100 * 1024 * 1024;      // 100MB
    static const size_t MAX_ARRAY_LENGTH = 1000000;               // 1M elements
    static const int MAX_POLY_DEGREE = 32768;                     // Maximum poly modulus
    static const int MAX_TENSOR_DIMENSIONS = 8;                   // Max tensor rank
    
    /**
     * Validate tensor dimensions
     */
    static bool isValidTensorShape(const std::vector<int>& shape);
    
    /**
     * Validate data size
     */
    static bool isValidDataSize(size_t size, size_t maxSize = MAX_TENSOR_SIZE);
    
    /**
     * Validate polynomial degree
     */
    static bool isValidPolyDegree(int degree);
    
    /**
     * Calculate total tensor elements
     */
    static size_t calculateTensorSize(const std::vector<int>& shape);
};

/**
 * Rate Limiter
 * Prevents DoS attacks and battery drain from expensive operations
 */
class RateLimiter {
public:
    static RateLimiter& getInstance();
    
    /**
     * Check if operation is allowed (not rate limited)
     * Returns true if allowed, false if rate limited
     */
    bool checkOperation(const std::string& operationType);
    
    /**
     * Record an operation completion
     */
    void recordOperation(const std::string& operationType);
    
    /**
     * Configure rate limits
     */
    void setRateLimit(const std::string& operationType, 
                     int maxOperations, 
                     int windowSeconds);
    
private:
    RateLimiter();
    
    struct RateLimit {
        int maxOperations;
        int windowSeconds;
        std::vector<std::chrono::steady_clock::time_point> timestamps;
    };
    
    std::map<std::string, RateLimit> rateLimits_;
    std::mutex mutex_;
    
    void initializeDefaults();
    void cleanupOldTimestamps(RateLimit& limit);
};

/**
 * File Validator
 * Validates file contents and metadata
 */
class FileValidator {
public:
    /**
     * Validate model file before loading
     */
    static bool isValidModelFile(const std::string& path);
    
    /**
     * Check file size
     */
    static bool isValidFileSize(const std::string& path, size_t maxSize);
    
    /**
     * Validate file extension
     */
    static bool hasValidExtension(const std::string& path, 
                                  const std::vector<std::string>& allowed);
};

/**
 * Cryptographic Parameter Validator
 */
class CryptoValidator {
public:
    /**
     * Validate security level
     */
    static bool isValidSecurityLevel(int securityLevel);
    
    /**
     * Validate polynomial modulus degree
     */
    static bool isValidPolyModulus(int degree);
    
    /**
     * Check if parameters provide adequate security
     */
    static bool providesAdequateSecurity(int polyDegree, int securityLevel);
    
    /**
     * Get recommended parameters for security level
     */
    static int getRecommendedPolyDegree(int securityLevel);
};

} // namespace security
} // namespace acondevicehomoinfer

#endif // SECURITY_UTILS_H

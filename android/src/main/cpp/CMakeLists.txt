cmake_minimum_required(VERSION 3.10)

project(acondevicehomoinfer)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compile options for optimization and warnings
add_compile_options(
    -Wall
    -Wextra
    -O3
    -ffast-math
    -march=native
)

# Find required libraries
find_library(log-lib log)
find_library(android-lib android)

# Add source files
add_library(
    acondevicehomoinfer
    SHARED
    acondevicehomoinfer.cpp
    jni_bridge.cpp
    seal_homomorphic.cpp
    ml_inference_engine.cpp
    security_utils.cpp
)

# Include directories
target_include_directories(
    acondevicehomoinfer
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link libraries
target_link_libraries(
    acondevicehomoinfer
    ${log-lib}
    ${android-lib}
)

# ============================================================================
# Cryptographic Library Integration
# ============================================================================

include(FetchContent)

# Microsoft SEAL for Homomorphic Encryption
FetchContent_Declare(
    seal
    GIT_REPOSITORY https://github.com/microsoft/SEAL.git
    GIT_TAG        v4.1.1
)

set(SEAL_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SEAL_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SEAL_BUILD_DEPS ON CACHE BOOL "" FORCE)
set(SEAL_USE_CXX17 ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(seal)

target_link_libraries(acondevicehomoinfer seal)

# Note: ZKP functionality (Groth16/PLONK) marked as optional advanced feature
# For ML inference focus, homomorphic encryption is the core requirement

# Set output directory
set_target_properties(
    acondevicehomoinfer
    PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../jniLibs/${ANDROID_ABI}"
)

# Export compile commands for IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

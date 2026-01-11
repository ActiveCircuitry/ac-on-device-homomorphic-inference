# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.1.0] - 2026-01-11

### Added
- Initial release of Active Circuitry On Device Homomorphic Inference Library
- Groth16 zkSNARK implementation with setup, prove, and verify operations
- PLONK zkSNARK implementation with universal setup and custom gates
- Homomorphic encryption support (BFV, CKKS, TFHE schemes)
- Homomorphic operations: addition, multiplication, rotation, relinearization
- Homomorphic inference engine for privacy-preserving ML
- Support for Conv2D, Dense, Activation, and Pooling layers
- Batch inference capabilities
- Key import/export functionality
- Performance metrics tracking
- Comprehensive example app
- Full API documentation
- C++ core library with JNI bindings for Android
- CMake build configuration
- Flutter plugin architecture

### Security
- Framework for secure key generation and management
- Placeholder implementations pending production crypto library integration
- Android platform support (minSdk 21)

### Documentation
- Comprehensive README with quick start guide
- API reference documentation
- Contributing guidelines
- MIT License

### Known Limitations
- Android only (iOS support planned)
- Placeholder cryptographic implementations (requires production library integration)
- No hardware acceleration yet (planned)

## [Unreleased]

### Planned
- Integration with Microsoft SEAL for production HE
- TFHE implementation
- iOS support
- Hardware acceleration (GPU/TPU)
- Model optimization tools
- Circuit compiler
- Key rotation support
- Multi-party computation features

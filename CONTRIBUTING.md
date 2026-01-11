# Contributing to Active Circuitry On Device Homomorphic Inference Library

Thank you for your interest in contributing to acondevicehomoinfer! We welcome contributions from the community.

## How to Contribute

### Reporting Issues

- Check existing issues before creating a new one
- Provide detailed information about the bug or feature request
- Include code examples and error messages when applicable
- Mention your Flutter version, Android SDK version, and device model

### Pull Requests

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Make your changes
4. Add tests for new functionality
5. Ensure all tests pass (`flutter test`)
6. Commit your changes (`git commit -m 'Add amazing feature'`)
7. Push to the branch (`git push origin feature/amazing-feature`)
8. Open a Pull Request

### Code Style

- Follow Dart style guidelines
- Use `flutter format` before committing
- Add documentation comments for public APIs
- Write clear commit messages

### Testing

- Add unit tests for new Dart code
- Add integration tests for platform channels
- Test on multiple Android devices/emulators
- Verify performance impact

### Areas We Need Help With

1. **Cryptographic Library Integration**
   - Integrate Microsoft SEAL for production-ready HE
   - Implement TFHE backend
   - Add libsnark bindings for Groth16

2. **Performance Optimization**
   - GPU/TPU acceleration
   - Memory optimization
   - Parallel processing

3. **New Features**
   - Additional ML layers (BatchNorm, ResNet blocks)
   - Circuit compiler for ZK proofs
   - Key rotation mechanisms

4. **Documentation**
   - More examples
   - Tutorials
   - API documentation improvements

5. **Platform Support**
   - iOS implementation
   - Windows/Linux desktop support

## Development Setup

```bash
# Clone your fork
git clone https://github.com/YOUR_USERNAME/acondevicehomoinfer.git
cd acondevicehomoinfer

# Add upstream remote
git remote add upstream https://github.com/activecircuitry/acondevicehomoinfer.git

# Install dependencies
flutter pub get

# Run tests
flutter test

# Build example
cd example
flutter run
```

## Code of Conduct

- Be respectful and inclusive
- Welcome newcomers
- Focus on constructive feedback
- Follow GitHub community guidelines

## Questions?

Contact us at activecircuitry@gmail.com or open a discussion on GitHub.

## License

By contributing, you agree that your contributions will be licensed under the MIT License.

# Quick Start Guide
## Active Circuitry On Device Homomorphic Inference Library

Welcome to the Active Circuitry On Device Homomorphic Inference Library! This guide will help you get started quickly.

## Installation

### 1. Add to Your Project

Add to `pubspec.yaml`:

```yaml
dependencies:
  acondevicehomoinfer: ^0.1.0
```

### 2. Install Dependencies

```bash
flutter pub get
```

### 3. Android Configuration

The library automatically configures Android settings. Ensure your `android/app/build.gradle` has:

```gradle
android {
    minSdk 21  // Minimum required
}
```

## Your First Program

### Initialize the Library

```dart
import 'package:acondevicehomoinfer/acondevicehomoinfer.dart';

void main() async {
  // Initialize
  final platform = AcondevicehomoinferPlatform.instance;
  bool initialized = await platform.initialize();
  
  if (initialized) {
    print('Library ready! Version: ${await platform.getVersion()}');
  }
}
```

### Generate Your First Proof

```dart
// Groth16 zkSNARK
final keys = await Groth16.setup('/path/to/circuit.r1cs');

final proof = await Groth16.prove(
  provingKey: keys['provingKey']!,
  publicInputs: ['1', '2'],
  privateInputs: ['secret'],
);

final isValid = await Groth16.verify(
  verificationKey: keys['verificationKey']!,
  proof: proof,
  publicInputs: ['1', '2'],
);

print('Proof is ${isValid ? "VALID ✓" : "INVALID ✗"}');
```

### Encrypt and Compute

```dart
// Generate keys
final keys = await HomomorphicEncryption.generateKeys(
  scheme: HomomorphicEncryption.EncryptionScheme.ckks,
);

// Encrypt numbers
final encrypted1 = await HomomorphicEncryption.encrypt(
  publicKey: keys['publicKey']!,
  data: [1.5, 2.5, 3.5],
  shape: [3],
);

final encrypted2 = await HomomorphicEncryption.encrypt(
  publicKey: keys['publicKey']!,
  data: [0.5, 1.5, 2.5],
  shape: [3],
);

// Add without decrypting!
final sum = await HomomorphicEncryption.add(
  tensor1: encrypted1,
  tensor2: encrypted2,
);

// Decrypt result
final result = await HomomorphicEncryption.decrypt(
  secretKey: keys['secretKey']!,
  encryptedTensor: sum,
);

print('Encrypted addition result: $result');
// Output: [2.0, 4.0, 6.0]
```

### Run ML Model on Encrypted Data

```dart
// Generate keys
final keys = await HomomorphicEncryption.generateKeys(
  scheme: HomomorphicEncryption.EncryptionScheme.ckks,
);

// Load your trained model
final modelId = await HomomorphicInference.loadModel(
  modelPath: '/sdcard/my_model.tflite',
  scheme: HomomorphicEncryption.EncryptionScheme.ckks,
);

// Encrypt sensitive input data
final encryptedInput = await HomomorphicEncryption.encrypt(
  publicKey: keys['publicKey']!,
  data: myImagePixels, // Your sensitive data
  shape: [1, 28, 28, 1],
);

// Run inference on encrypted data
final encryptedOutput = await HomomorphicInference.infer(
  modelId: modelId,
  input: encryptedInput,
  publicKey: keys['publicKey']!,
  relinKey: keys['relinKey'],
);

// Decrypt final result
final prediction = await HomomorphicEncryption.decrypt(
  secretKey: keys['secretKey']!,
  encryptedTensor: encryptedOutput,
);

print('Prediction: $prediction');
```

## Common Use Cases

### 1. Private Medical Diagnosis

```dart
// Doctor encrypts patient data
final patientData = await HomomorphicEncryption.encrypt(
  publicKey: hospitalPublicKey,
  data: medicalReadings,
  shape: [10],
);

// Hospital runs diagnosis model without seeing raw data
final diagnosis = await HomomorphicInference.infer(
  modelId: diagnosticModel,
  input: patientData,
  publicKey: hospitalPublicKey,
);

// Only patient can decrypt the diagnosis
final result = await HomomorphicEncryption.decrypt(
  secretKey: patientSecretKey,
  encryptedTensor: diagnosis,
);
```

### 2. Verify Computation Without Revealing Input

```dart
// Prover: "I know x such that x^2 = 9"
final proof = await Groth16.prove(
  provingKey: pk,
  publicInputs: ['9'],      // Public: the result
  privateInputs: ['3'],     // Private: the input
);

// Verifier: Confirms the claim without learning x
final verified = await Groth16.verify(
  verificationKey: vk,
  proof: proof,
  publicInputs: ['9'],
);
// verified = true, but verifier never learns x = 3
```

### 3. Secure Multi-Party Computation

```dart
// Alice encrypts her data with her key
final aliceData = await HomomorphicEncryption.encrypt(
  publicKey: aliceKeys['publicKey']!,
  data: [100.0], // Alice's salary
  shape: [1],
);

// Bob encrypts his data with Alice's public key
final bobData = await HomomorphicEncryption.encrypt(
  publicKey: aliceKeys['publicKey']!,
  data: [120.0], // Bob's salary
  shape: [1],
);

// Compute average without revealing individual salaries
final sum = await HomomorphicEncryption.add(
  tensor1: aliceData,
  tensor2: bobData,
);

final average = await HomomorphicEncryption.multiplyPlain(
  tensor: sum,
  scalar: 0.5,
);

// Result: 110.0 (average) without revealing individual values
```

## Performance Tips

### 1. Choose the Right Encryption Scheme

```dart
// For integer arithmetic (exact)
HomomorphicEncryption.EncryptionScheme.bfv

// For ML inference (approximate, faster)
HomomorphicEncryption.EncryptionScheme.ckks

// For boolean circuits
HomomorphicEncryption.EncryptionScheme.tfhe
```

### 2. Manage Noise Budget

```dart
// Check noise level
if (encryptedTensor.isNoiseCritical) {
  // Relinearize to reduce noise
  encryptedTensor = await HomomorphicEncryption.relinearize(
    tensor: encryptedTensor,
    relinKey: keys['relinKey']!,
  );
}
```

### 3. Batch Operations

```dart
// Instead of multiple individual inferences
for (var input in inputs) {
  await HomomorphicInference.infer(...);  // Slow
}

// Use batch inference
final outputs = await HomomorphicInference.inferBatch(
  modelId: modelId,
  inputs: encryptedInputs,  // Fast
  publicKey: publicKey,
);
```

## Troubleshooting

### Library Won't Initialize

```dart
try {
  bool initialized = await platform.initialize();
  if (!initialized) {
    // Check device support
    bool supported = await platform.isDeviceSupported();
    if (!supported) {
      print('Device does not support required features');
    }
  }
} catch (e) {
  print('Initialization error: $e');
}
```

### Native Library Not Found

Ensure your `android/build.gradle` includes:

```gradle
externalNativeBuild {
    cmake {
        path "src/main/cpp/CMakeLists.txt"
    }
}
```

### Performance Issues

1. Use CKKS for ML inference (faster than BFV)
2. Reduce polynomial modulus degree for faster operations
3. Use batch operations when possible
4. Monitor noise budget and relinearize proactively

## Next Steps

1. **Read the Full Documentation**: See [README.md](README.md)
2. **Explore Examples**: Check the [example/](example/) directory
3. **Integrate Crypto Libraries**: For production use, integrate Microsoft SEAL, libsnark, TFHE
4. **Join the Community**: Report issues and contribute on GitHub

## Support

- **Email**: activecircuitry@gmail.com
- **GitHub**: [acondevicehomoinfer](https://github.com/activecircuitry/acondevicehomoinfer)
- **Documentation**: [pub.dev/documentation](https://pub.dev/documentation/acondevicehomoinfer)

---

**Happy coding with privacy! 🔐**

*Active Circuitry Private Ltd. | Zeng Han Jun*

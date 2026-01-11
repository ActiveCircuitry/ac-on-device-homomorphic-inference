# Developer Guide: Integrating Your ML Model

## Quick Start for ML Developers

This guide shows you how to quickly integrate your small ML model with homomorphic encryption for privacy-preserving inference.

### Prerequisites
- Flutter 3.0+
- Android NDK r21 or later
- A trained ML model (TensorFlow, PyTorch, etc.)

### Step 1: Install the Library

Add to your `pubspec.yaml`:
```yaml
dependencies:
  acondevicehomoinfer: ^0.1.0
```

### Step 2: Initialize the Library

```dart
import 'package:acondevicehomoinfer/acondevicehomoinfer.dart';

// Initialize once at app startup
await Acondevicehomoinfer.initialize();
```

### Step 3: Generate Encryption Keys

```dart
// Generate keys for homomorphic encryption
final keys = await HomomorphicEncryption.generateKeys(
  scheme: HomomorphicEncryption.EncryptionScheme.ckks,
  securityLevel: 128,
  polyModulusDegree: 8192, // Higher = more secure but slower
);

// Save keys securely
final publicKey = keys['publicKey']!;
final secretKey = keys['secretKey']!;
final relinKey = keys['relinKey']!;
```

### Step 4: Prepare Your Model

#### Option A: Use Built-in MNIST Example
```dart
// Load the example MNIST model
final modelId = await HomomorphicInference.loadModel(
  modelPath: 'mnist_example',  // Built-in model
  scheme: HomomorphicEncryption.EncryptionScheme.ckks,
);
```

#### Option B: Convert Your Own Model

Create a JSON configuration file for your model:

```json
{
  "name": "my_model",
  "inputShape": [1, 28, 28, 1],
  "outputShape": [1, 10],
  "layers": [
    {
      "type": "conv2d",
      "filters": 16,
      "kernelSize": 3,
      "stride": 1,
      "activation": "relu"
    },
    {
      "type": "pooling",
      "poolSize": 2,
      "stride": 2
    },
    {
      "type": "dense",
      "units": 10
    }
  ]
}
```

Then load it:
```dart
final modelId = await HomomorphicInference.loadModel(
  modelPath: 'assets/my_model.json',
  scheme: HomomorphicEncryption.EncryptionScheme.ckks,
);
```

### Step 5: Encrypt Input Data

```dart
// Your input data (e.g., image pixels normalized to [0, 1])
List<double> inputData = [
  // 784 values for 28x28 MNIST image
  0.0, 0.1, 0.2, ...,
];

// Encrypt the input
final encryptedInput = await HomomorphicEncryption.encrypt(
  publicKey: publicKey,
  data: inputData,
  shape: [1, 28, 28, 1],
);
```

### Step 6: Run Inference on Encrypted Data

```dart
// Perform inference without decrypting!
final encryptedOutput = await HomomorphicInference.infer(
  modelId: modelId,
  input: encryptedInput,
  publicKey: publicKey,
  relinKey: relinKey,
);

print('Inference completed on encrypted data!');
```

### Step 7: Decrypt Results

```dart
// Decrypt the output to get predictions
final predictions = await HomomorphicEncryption.decrypt(
  secretKey: secretKey,
  encryptedTensor: encryptedOutput,
);

// Get the predicted class
int predictedClass = predictions.indexOf(predictions.reduce((a, b) => a > b ? a : b));
print('Predicted class: $predictedClass');
```

## Complete Example: Image Classification

```dart
import 'package:acondevicehomoinfer/acondevicehomoinfer.dart';
import 'package:image/image.dart' as img;

class SecureImageClassifier {
  String? _publicKey;
  String? _secretKey;
  String? _relinKey;
  String? _modelId;
  
  Future<void> initialize() async {
    // Initialize library
    await Acondevicehomoinfer.initialize();
    
    // Generate keys
    final keys = await HomomorphicEncryption.generateKeys(
      scheme: HomomorphicEncryption.EncryptionScheme.ckks,
      securityLevel: 128,
      polyModulusDegree: 8192,
    );
    
    _publicKey = keys['publicKey'];
    _secretKey = keys['secretKey'];
    _relinKey = keys['relinKey'];
    
    // Load model
    _modelId = await HomomorphicInference.loadModel(
      modelPath: 'mnist_example',
      scheme: HomomorphicEncryption.EncryptionScheme.ckks,
    );
  }
  
  Future<int> classifyImage(img.Image image) async {
    // Preprocess image
    final resized = img.copyResize(image, width: 28, height: 28);
    final grayscale = img.grayscale(resized);
    
    // Convert to normalized pixel values
    List<double> pixels = [];
    for (int y = 0; y < 28; y++) {
      for (int x = 0; x < 28; x++) {
        int pixel = grayscale.getPixel(x, y);
        pixels.add(img.getRed(pixel) / 255.0);
      }
    }
    
    // Encrypt input
    final encrypted = await HomomorphicEncryption.encrypt(
      publicKey: _publicKey!,
      data: pixels,
      shape: [1, 28, 28, 1],
    );
    
    // Run inference on encrypted data
    final encryptedOutput = await HomomorphicInference.infer(
      modelId: _modelId!,
      input: encrypted,
      publicKey: _publicKey!,
      relinKey: _relinKey,
    );
    
    // Decrypt results
    final predictions = await HomomorphicEncryption.decrypt(
      secretKey: _secretKey!,
      encryptedTensor: encryptedOutput,
    );
    
    // Return predicted class
    return predictions.indexOf(predictions.reduce((a, b) => a > b ? a : b));
  }
  
  Future<void> dispose() async {
    // Cleanup resources
    // Keys are automatically managed
  }
}

// Usage
void main() async {
  final classifier = SecureImageClassifier();
  await classifier.initialize();
  
  // Load and classify an image
  final image = img.decodeImage(File('digit.png').readAsBytesSync())!;
  final prediction = await classifier.classifyImage(image);
  
  print('Predicted digit: $prediction');
}
```

## Performance Considerations

### Recommended Parameters for Different Use Cases

| Use Case | Poly Degree | Security | Inference Time | Memory |
|----------|-------------|----------|----------------|--------|
| Quick Testing | 4096 | 128-bit | ~2-5s | ~100MB |
| Production (Balanced) | 8192 | 128-bit | ~5-10s | ~200MB |
| High Security | 16384 | 192-bit | ~15-30s | ~500MB |

### Model Complexity Guidelines

For best performance on mobile devices:
- **Simple models**: ≤ 3 layers, ≤ 1000 parameters
- **Medium models**: 3-5 layers, 1000-10000 parameters
- **Complex models**: May require batch processing or server offload

### Optimization Tips

1. **Use CKKS scheme** for floating-point operations (recommended for ML)
2. **Reduce model size**: Use fewer filters/neurons
3. **Approximate activations**: Square function (x²) is faster than ReLU approximation
4. **Batch operations**: Process multiple inputs together when possible
5. **Reuse keys**: Generate once, use many times

## Supported Layer Types

### Convolutional Layer (Conv2D)
```dart
// Automatically handled when loading models
// Supports: filters, kernel size, stride, padding
```

### Dense/Fully Connected Layer
```dart
// Matrix multiplication on encrypted data
// Supports: arbitrary weight matrices
```

### Activation Functions
- **Square** (x²): Native, fast, recommended
- **ReLU**: Polynomial approximation (7th degree)
- **Sigmoid**: Polynomial approximation (7th degree)
- **Tanh**: Polynomial approximation (7th degree)

### Pooling
- **Average Pooling**: Supported with rotation
- **Max Pooling**: Not natively supported (use average as approximation)

## Troubleshooting

### "Encryption failed" or "Invalid context"
- Ensure you've called `initialize()` first
- Check that poly modulus degree is a power of 2 (4096, 8192, 16384)

### "Out of memory"
- Reduce poly modulus degree
- Simplify your model
- Process in smaller batches

### Slow inference
- Use smaller poly modulus degree (4096 for testing)
- Reduce number of layers
- Use square activation instead of polynomial approximations

### "Model not found"
- Ensure JSON file is in assets and listed in `pubspec.yaml`
- Check JSON format matches the schema

## Advanced: Custom Model Architecture

```dart
// Example: Create a simple 2-layer network programmatically
final config = {
  "layers": [
    {
      "type": "dense",
      "weights": List.generate(784 * 128, (i) => 0.01), // Load your weights
      "biases": List.filled(128, 0.0),
    },
    {
      "type": "activation",
      "activationType": "square",
    },
    {
      "type": "dense",
      "weights": List.generate(128 * 10, (i) => 0.01),
      "biases": List.filled(10, 0.0),
    },
  ],
};

// Save and load
File('my_model.json').writeAsStringSync(jsonEncode(config));
```

## Security Best Practices

1. **Store secret keys securely**: Use Flutter secure_storage or platform keychain
2. **Never transmit secret keys**: Only public keys should leave the device
3. **Rotate keys periodically**: Generate new keys for sensitive applications
4. **Validate inputs**: Ensure data is properly normalized before encryption

## Next Steps

- Explore the [API Reference](API.md)
- See [Advanced Examples](examples/)
- Join our [Discord community](https://discord.gg/activecircuitry)
- Read about [Homomorphic Encryption](docs/HE_BACKGROUND.md)

## Support

For issues, feature requests, or questions:
- GitHub Issues: https://github.com/activecircuitry/acondevicehomoinfer/issues
- Email: activecircuitry@gmail.com

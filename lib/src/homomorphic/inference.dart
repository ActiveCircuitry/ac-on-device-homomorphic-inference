import 'package:flutter/services.dart';
import '../models/encrypted_tensor.dart';
import 'encryption.dart';

/// Homomorphic Inference Engine
///
/// Performs ML model inference on encrypted data without decryption.
/// Supports common neural network layers and operations.
class HomomorphicInference {
  static const MethodChannel _channel = MethodChannel('acondevicehomoinfer/inference');

  /// Load an ML model for homomorphic inference
  ///
  /// [modelPath] - Path to the model file (TFLite, ONNX, or custom format)
  /// [scheme] - Encryption scheme to use for inference
  /// Returns model identifier
  static Future<String> loadModel({
    required String modelPath,
    required EncryptionScheme scheme,
  }) async {
    try {
      final result = await _channel.invokeMethod<String>('loadModel', {
        'modelPath': modelPath,
        'scheme': scheme.name,
      });
      return result ?? '';
    } on PlatformException catch (e) {
      throw Exception('Model loading failed: ${e.message}');
    }
  }

  /// Perform inference on encrypted input
  ///
  /// [modelId] - Model identifier from loadModel
  /// [input] - Encrypted input tensor
  /// [publicKey] - Public key for homomorphic operations
  /// [relinKey] - Relinearization key (optional but recommended)
  /// Returns encrypted output tensor
  static Future<EncryptedTensor> infer({
    required String modelId,
    required EncryptedTensor input,
    required String publicKey,
    String? relinKey,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('infer', {
        'modelId': modelId,
        'input': input.toMap(),
        'publicKey': publicKey,
        'relinKey': relinKey,
      });
      
      if (result == null) {
        throw Exception('Inference returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Inference failed: ${e.message}');
    }
  }

  /// Perform batch inference on multiple encrypted inputs
  ///
  /// More efficient than individual inferences when processing multiple samples
  static Future<List<EncryptedTensor>> inferBatch({
    required String modelId,
    required List<EncryptedTensor> inputs,
    required String publicKey,
    String? relinKey,
  }) async {
    try {
      final result = await _channel.invokeMethod<List>('inferBatch', {
        'modelId': modelId,
        'inputs': inputs.map((t) => t.toMap()).toList(),
        'publicKey': publicKey,
        'relinKey': relinKey,
      });
      
      if (result == null) {
        throw Exception('Batch inference returned null');
      }
      
      return result
          .map((item) => EncryptedTensor.fromMap(Map<String, dynamic>.from(item)))
          .toList();
    } on PlatformException catch (e) {
      throw Exception('Batch inference failed: ${e.message}');
    }
  }

  /// Apply a convolution layer to encrypted tensor
  ///
  /// [input] - Encrypted input tensor
  /// [kernelWeights] - Plain kernel weights
  /// [bias] - Plain bias values (optional)
  /// [stride] - Convolution stride
  /// [padding] - Padding mode ('same' or 'valid')
  static Future<EncryptedTensor> conv2d({
    required EncryptedTensor input,
    required List<double> kernelWeights,
    List<double>? bias,
    int stride = 1,
    String padding = 'same',
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('conv2d', {
        'input': input.toMap(),
        'kernelWeights': kernelWeights,
        'bias': bias,
        'stride': stride,
        'padding': padding,
      });
      
      if (result == null) {
        throw Exception('Conv2D returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Conv2D failed: ${e.message}');
    }
  }

  /// Apply a fully connected (dense) layer to encrypted tensor
  static Future<EncryptedTensor> dense({
    required EncryptedTensor input,
    required List<double> weights,
    List<double>? bias,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('dense', {
        'input': input.toMap(),
        'weights': weights,
        'bias': bias,
      });
      
      if (result == null) {
        throw Exception('Dense layer returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Dense layer failed: ${e.message}');
    }
  }

  /// Apply polynomial activation approximation
  ///
  /// Since exact activations like ReLU can't be computed homomorphically,
  /// we use polynomial approximations
  static Future<EncryptedTensor> activation({
    required EncryptedTensor input,
    required String activationType, // 'square', 'polynomial', 'approx_relu'
    List<double>? coefficients,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('activation', {
        'input': input.toMap(),
        'activationType': activationType,
        'coefficients': coefficients,
      });
      
      if (result == null) {
        throw Exception('Activation returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Activation failed: ${e.message}');
    }
  }

  /// Apply average pooling to encrypted tensor
  static Future<EncryptedTensor> averagePooling({
    required EncryptedTensor input,
    required int poolSize,
    int stride = 2,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('averagePooling', {
        'input': input.toMap(),
        'poolSize': poolSize,
        'stride': stride,
      });
      
      if (result == null) {
        throw Exception('Average pooling returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Average pooling failed: ${e.message}');
    }
  }

  /// Get model information
  static Future<Map<String, dynamic>> getModelInfo(String modelId) async {
    try {
      final result = await _channel.invokeMethod<Map>('getModelInfo', {
        'modelId': modelId,
      });
      return Map<String, dynamic>.from(result ?? {});
    } on PlatformException catch (e) {
      throw Exception('Failed to get model info: ${e.message}');
    }
  }

  /// Unload model from memory
  static Future<bool> unloadModel(String modelId) async {
    try {
      final result = await _channel.invokeMethod<bool>('unloadModel', {
        'modelId': modelId,
      });
      return result ?? false;
    } on PlatformException catch (e) {
      throw Exception('Failed to unload model: ${e.message}');
    }
  }

  /// Get performance metrics for last inference
  static Future<Map<String, dynamic>> getPerformanceMetrics() async {
    try {
      final result = await _channel.invokeMethod<Map>('getPerformanceMetrics');
      return Map<String, dynamic>.from(result ?? {});
    } on PlatformException catch (e) {
      throw Exception('Failed to get performance metrics: ${e.message}');
    }
  }
}

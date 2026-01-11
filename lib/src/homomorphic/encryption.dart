import 'package:flutter/services.dart';
import '../models/encrypted_tensor.dart';

/// Encryption scheme types
enum EncryptionScheme {
  bfv,      // Brakerski-Fan-Vercauteren (integer arithmetic)
  ckks,     // Cheon-Kim-Kim-Song (approximate arithmetic)
  tfhe,     // Torus Fully Homomorphic Encryption (binary operations)
}

/// Homomorphic Encryption Manager
///
/// Provides homomorphic encryption capabilities for ML model inference.
/// Supports operations on encrypted data without decryption.
class HomomorphicEncryption {
  static const MethodChannel _channel = MethodChannel('acondevicehomoinfer/homomorphic');

  /// Generate encryption parameters and keys
  ///
  /// [scheme] - The encryption scheme to use
  /// [securityLevel] - Security level in bits (128, 192, or 256)
  /// [polyModulusDegree] - Polynomial modulus degree (power of 2)
  /// Returns a map with publicKey, secretKey, and relinKey identifiers
  static Future<Map<String, String>> generateKeys({
    required EncryptionScheme scheme,
    int securityLevel = 128,
    int polyModulusDegree = 8192,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('generateKeys', {
        'scheme': scheme.name,
        'securityLevel': securityLevel,
        'polyModulusDegree': polyModulusDegree,
      });
      return Map<String, String>.from(result ?? {});
    } on PlatformException catch (e) {
      throw Exception('Key generation failed: ${e.message}');
    }
  }

  /// Encrypt a tensor
  ///
  /// [publicKey] - Public key identifier
  /// [data] - List of numerical values to encrypt
  /// [shape] - Shape of the tensor (e.g., [28, 28] for image)
  /// Returns an EncryptedTensor
  static Future<EncryptedTensor> encrypt({
    required String publicKey,
    required List<double> data,
    required List<int> shape,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('encrypt', {
        'publicKey': publicKey,
        'data': data,
        'shape': shape,
      });
      
      if (result == null) {
        throw Exception('Encryption returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Encryption failed: ${e.message}');
    }
  }

  /// Decrypt a tensor
  ///
  /// [secretKey] - Secret key identifier
  /// [encryptedTensor] - The encrypted tensor to decrypt
  /// Returns the decrypted data as a list
  static Future<List<double>> decrypt({
    required String secretKey,
    required EncryptedTensor encryptedTensor,
  }) async {
    try {
      final result = await _channel.invokeMethod<List>('decrypt', {
        'secretKey': secretKey,
        'encryptedData': encryptedTensor.toMap(),
      });
      return List<double>.from(result ?? []);
    } on PlatformException catch (e) {
      throw Exception('Decryption failed: ${e.message}');
    }
  }

  /// Add two encrypted tensors (homomorphic addition)
  static Future<EncryptedTensor> add({
    required EncryptedTensor tensor1,
    required EncryptedTensor tensor2,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('add', {
        'tensor1': tensor1.toMap(),
        'tensor2': tensor2.toMap(),
      });
      
      if (result == null) {
        throw Exception('Addition returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Homomorphic addition failed: ${e.message}');
    }
  }

  /// Multiply two encrypted tensors (homomorphic multiplication)
  static Future<EncryptedTensor> multiply({
    required EncryptedTensor tensor1,
    required EncryptedTensor tensor2,
    String? relinKey,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('multiply', {
        'tensor1': tensor1.toMap(),
        'tensor2': tensor2.toMap(),
        'relinKey': relinKey,
      });
      
      if (result == null) {
        throw Exception('Multiplication returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Homomorphic multiplication failed: ${e.message}');
    }
  }

  /// Multiply encrypted tensor by plaintext scalar
  static Future<EncryptedTensor> multiplyPlain({
    required EncryptedTensor tensor,
    required double scalar,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('multiplyPlain', {
        'tensor': tensor.toMap(),
        'scalar': scalar,
      });
      
      if (result == null) {
        throw Exception('Plain multiplication returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Plain multiplication failed: ${e.message}');
    }
  }

  /// Rotate (shift) encrypted tensor elements
  static Future<EncryptedTensor> rotate({
    required EncryptedTensor tensor,
    required int steps,
    String? galoisKey,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('rotate', {
        'tensor': tensor.toMap(),
        'steps': steps,
        'galoisKey': galoisKey,
      });
      
      if (result == null) {
        throw Exception('Rotation returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Rotation failed: ${e.message}');
    }
  }

  /// Relinearize after multiplication to reduce noise
  static Future<EncryptedTensor> relinearize({
    required EncryptedTensor tensor,
    required String relinKey,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('relinearize', {
        'tensor': tensor.toMap(),
        'relinKey': relinKey,
      });
      
      if (result == null) {
        throw Exception('Relinearization returned null');
      }
      
      return EncryptedTensor.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Relinearization failed: ${e.message}');
    }
  }

  /// Export public key for sharing
  static Future<String> exportPublicKey(String keyId) async {
    try {
      final result = await _channel.invokeMethod<String>('exportPublicKey', {
        'keyId': keyId,
      });
      return result ?? '';
    } on PlatformException catch (e) {
      throw Exception('Failed to export public key: ${e.message}');
    }
  }

  /// Import a public key
  static Future<String> importPublicKey(String keyData) async {
    try {
      final result = await _channel.invokeMethod<String>('importPublicKey', {
        'keyData': keyData,
      });
      return result ?? '';
    } on PlatformException catch (e) {
      throw Exception('Failed to import public key: ${e.message}');
    }
  }
}

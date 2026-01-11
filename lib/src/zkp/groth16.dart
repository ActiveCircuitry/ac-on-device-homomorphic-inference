import 'package:flutter/services.dart';
import '../models/zkp_proof.dart';

/// Groth16 Zero-Knowledge Proof Generator
///
/// Implements the Groth16 zkSNARK protocol for efficient zero-knowledge proofs.
/// Suitable for applications requiring constant-size proofs and fast verification.
class Groth16 {
  static const MethodChannel _channel = MethodChannel('acondevicehomoinfer/groth16');

  /// Setup the Groth16 proving and verification keys
  ///
  /// [circuitPath] - Path to the circuit definition file
  /// Returns a map containing proving key and verification key identifiers
  static Future<Map<String, String>> setup(String circuitPath) async {
    try {
      final result = await _channel.invokeMethod<Map>('setup', {
        'circuitPath': circuitPath,
      });
      return Map<String, String>.from(result ?? {});
    } on PlatformException catch (e) {
      throw Exception('Groth16 setup failed: ${e.message}');
    }
  }

  /// Generate a zero-knowledge proof
  ///
  /// [provingKey] - Identifier for the proving key from setup
  /// [publicInputs] - List of public inputs to the circuit
  /// [privateInputs] - List of private witness values
  /// Returns a ZKProof object containing the proof data
  static Future<ZKProof> prove({
    required String provingKey,
    required List<String> publicInputs,
    required List<String> privateInputs,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('prove', {
        'provingKey': provingKey,
        'publicInputs': publicInputs,
        'privateInputs': privateInputs,
      });
      
      if (result == null) {
        throw Exception('Proof generation returned null');
      }
      
      return ZKProof.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('Groth16 proof generation failed: ${e.message}');
    }
  }

  /// Verify a zero-knowledge proof
  ///
  /// [verificationKey] - Identifier for the verification key from setup
  /// [proof] - The ZKProof to verify
  /// [publicInputs] - List of public inputs that should match the proof
  /// Returns true if the proof is valid, false otherwise
  static Future<bool> verify({
    required String verificationKey,
    required ZKProof proof,
    required List<String> publicInputs,
  }) async {
    try {
      final result = await _channel.invokeMethod<bool>('verify', {
        'verificationKey': verificationKey,
        'proof': proof.toMap(),
        'publicInputs': publicInputs,
      });
      return result ?? false;
    } on PlatformException catch (e) {
      throw Exception('Groth16 verification failed: ${e.message}');
    }
  }

  /// Export proving key for later use
  static Future<String> exportProvingKey(String keyId) async {
    try {
      final result = await _channel.invokeMethod<String>('exportProvingKey', {
        'keyId': keyId,
      });
      return result ?? '';
    } on PlatformException catch (e) {
      throw Exception('Failed to export proving key: ${e.message}');
    }
  }

  /// Import a previously exported proving key
  static Future<String> importProvingKey(String keyData) async {
    try {
      final result = await _channel.invokeMethod<String>('importProvingKey', {
        'keyData': keyData,
      });
      return result ?? '';
    } on PlatformException catch (e) {
      throw Exception('Failed to import proving key: ${e.message}');
    }
  }
}

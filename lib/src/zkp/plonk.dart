import 'package:flutter/services.dart';
import '../models/zkp_proof.dart';

/// PLONK Zero-Knowledge Proof Generator
///
/// Implements the PLONK universal zkSNARK protocol with support for
/// custom gates and lookup tables. Offers more flexibility than Groth16
/// with a universal trusted setup.
class PLONK {
  static const MethodChannel _channel = MethodChannel('acondevicehomoinfer/plonk');

  /// Setup the PLONK universal parameters
  ///
  /// [maxConstraints] - Maximum number of constraints the setup will support
  /// Returns a universal setup identifier that can be used for multiple circuits
  static Future<String> universalSetup(int maxConstraints) async {
    try {
      final result = await _channel.invokeMethod<String>('universalSetup', {
        'maxConstraints': maxConstraints,
      });
      return result ?? '';
    } on PlatformException catch (e) {
      throw Exception('PLONK universal setup failed: ${e.message}');
    }
  }

  /// Compile a circuit using the universal setup
  ///
  /// [setupId] - Universal setup identifier
  /// [circuitPath] - Path to the circuit definition
  /// Returns verification key identifier for this specific circuit
  static Future<String> compileCircuit({
    required String setupId,
    required String circuitPath,
  }) async {
    try {
      final result = await _channel.invokeMethod<String>('compileCircuit', {
        'setupId': setupId,
        'circuitPath': circuitPath,
      });
      return result ?? '';
    } on PlatformException catch (e) {
      throw Exception('PLONK circuit compilation failed: ${e.message}');
    }
  }

  /// Generate a PLONK proof
  ///
  /// [setupId] - Universal setup identifier
  /// [circuitId] - Compiled circuit identifier
  /// [publicInputs] - List of public inputs
  /// [privateInputs] - List of private witness values
  /// Returns a ZKProof object
  static Future<ZKProof> prove({
    required String setupId,
    required String circuitId,
    required List<String> publicInputs,
    required List<String> privateInputs,
  }) async {
    try {
      final result = await _channel.invokeMethod<Map>('prove', {
        'setupId': setupId,
        'circuitId': circuitId,
        'publicInputs': publicInputs,
        'privateInputs': privateInputs,
      });
      
      if (result == null) {
        throw Exception('Proof generation returned null');
      }
      
      return ZKProof.fromMap(Map<String, dynamic>.from(result));
    } on PlatformException catch (e) {
      throw Exception('PLONK proof generation failed: ${e.message}');
    }
  }

  /// Verify a PLONK proof
  ///
  /// [verificationKey] - Verification key from circuit compilation
  /// [proof] - The ZKProof to verify
  /// [publicInputs] - List of public inputs
  /// Returns true if proof is valid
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
      throw Exception('PLONK verification failed: ${e.message}');
    }
  }

  /// Create a custom gate for the circuit
  ///
  /// [gateType] - Type of custom gate (e.g., 'range_check', 'xor')
  /// [parameters] - Gate-specific parameters
  /// Returns gate identifier
  static Future<String> createCustomGate({
    required String gateType,
    required Map<String, dynamic> parameters,
  }) async {
    try {
      final result = await _channel.invokeMethod<String>('createCustomGate', {
        'gateType': gateType,
        'parameters': parameters,
      });
      return result ?? '';
    } on PlatformException catch (e) {
      throw Exception('Failed to create custom gate: ${e.message}');
    }
  }

  /// Add a lookup table to the circuit
  ///
  /// [tableData] - The lookup table data
  /// Returns table identifier
  static Future<String> addLookupTable(List<List<String>> tableData) async {
    try {
      final result = await _channel.invokeMethod<String>('addLookupTable', {
        'tableData': tableData,
      });
      return result ?? '';
    } on PlatformException catch (e) {
      throw Exception('Failed to add lookup table: ${e.message}');
    }
  }
}

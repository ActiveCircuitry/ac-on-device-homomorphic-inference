import 'package:flutter_test/flutter_test.dart';
import 'package:acondevicehomoinfer/acondevicehomoinfer.dart';

void main() {
  group('AcondeviceHomoInfer Platform Tests', () {
    test('Platform instance is not null', () {
      expect(AcondevicehomoinferPlatform.instance, isNotNull);
    });

    test('Version string is returned', () async {
      final platform = AcondevicehomoinferPlatform.instance;
      final version = await platform.getVersion();
      expect(version, isNotEmpty);
    });
  });

  group('ZKProof Model Tests', () {
    test('ZKProof can be created from map', () {
      final map = {
        'id': 'proof_123',
        'protocol': 'groth16',
        'proofData': 'abc123',
        'publicInputs': ['1', '2', '3'],
        'timestamp': 1234567890,
        'sizeBytes': 256,
      };

      final proof = ZKProof.fromMap(map);

      expect(proof.id, 'proof_123');
      expect(proof.protocol, 'groth16');
      expect(proof.proofData, 'abc123');
      expect(proof.publicInputs, ['1', '2', '3']);
      expect(proof.sizeBytes, 256);
    });

    test('ZKProof can be converted to map', () {
      final proof = ZKProof(
        id: 'proof_456',
        protocol: 'plonk',
        proofData: 'def456',
        publicInputs: ['4', '5'],
        timestamp: DateTime.fromMillisecondsSinceEpoch(1234567890),
        sizeBytes: 384,
      );

      final map = proof.toMap();

      expect(map['id'], 'proof_456');
      expect(map['protocol'], 'plonk');
      expect(map['publicInputs'], ['4', '5']);
      expect(map['sizeBytes'], 384);
    });

    test('ZKProof equality works correctly', () {
      final proof1 = ZKProof(
        id: 'proof_1',
        protocol: 'groth16',
        proofData: 'data',
        publicInputs: ['1'],
        timestamp: DateTime.now(),
        sizeBytes: 100,
      );

      final proof2 = ZKProof(
        id: 'proof_1',
        protocol: 'groth16',
        proofData: 'data',
        publicInputs: ['1'],
        timestamp: DateTime.now(),
        sizeBytes: 100,
      );

      expect(proof1, equals(proof2));
    });
  });

  group('EncryptedTensor Model Tests', () {
    test('EncryptedTensor can be created from map', () {
      final map = {
        'id': 'tensor_123',
        'ciphertext': 'encrypted_data',
        'shape': [2, 2],
        'scheme': 'ckks',
        'noiseBudget': 100,
        'scale': 1048576.0,
        'timestamp': 1234567890,
      };

      final tensor = EncryptedTensor.fromMap(map);

      expect(tensor.id, 'tensor_123');
      expect(tensor.shape, [2, 2]);
      expect(tensor.scheme, 'ckks');
      expect(tensor.noiseBudget, 100);
    });

    test('EncryptedTensor size calculation works', () {
      final tensor = EncryptedTensor(
        id: 'tensor_1',
        ciphertext: 'data',
        shape: [3, 4, 5],
        scheme: 'bfv',
        timestamp: DateTime.now(),
      );

      expect(tensor.size, 60); // 3 * 4 * 5
      expect(tensor.dimensions, 3);
    });

    test('EncryptedTensor type checks work', () {
      final scalar = EncryptedTensor(
        id: 't1',
        ciphertext: 'data',
        shape: [1],
        scheme: 'ckks',
        timestamp: DateTime.now(),
      );

      final vector = EncryptedTensor(
        id: 't2',
        ciphertext: 'data',
        shape: [10],
        scheme: 'ckks',
        timestamp: DateTime.now(),
      );

      final matrix = EncryptedTensor(
        id: 't3',
        ciphertext: 'data',
        shape: [3, 4],
        scheme: 'ckks',
        timestamp: DateTime.now(),
      );

      expect(scalar.isScalar, true);
      expect(vector.isVector, true);
      expect(matrix.isMatrix, true);
    });

    test('Noise budget critical check works', () {
      final criticalTensor = EncryptedTensor(
        id: 't1',
        ciphertext: 'data',
        shape: [2, 2],
        scheme: 'bfv',
        noiseBudget: 15,
        timestamp: DateTime.now(),
      );

      final safeTensor = EncryptedTensor(
        id: 't2',
        ciphertext: 'data',
        shape: [2, 2],
        scheme: 'bfv',
        noiseBudget: 80,
        timestamp: DateTime.now(),
      );

      expect(criticalTensor.isNoiseCritical, true);
      expect(safeTensor.isNoiseCritical, false);
    });
  });

  group('Encryption Scheme Tests', () {
    test('Encryption schemes are defined', () {
      expect(EncryptionScheme.bfv, isNotNull);
      expect(EncryptionScheme.ckks, isNotNull);
      expect(EncryptionScheme.tfhe, isNotNull);
    });
  });
}

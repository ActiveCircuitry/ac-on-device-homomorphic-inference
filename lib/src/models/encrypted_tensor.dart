/// Encrypted tensor data structure for homomorphic operations
///
/// Represents a tensor that has been encrypted using homomorphic encryption
class EncryptedTensor {
  /// Tensor identifier
  final String id;

  /// Encrypted data (serialized ciphertext)
  final String ciphertext;

  /// Shape of the tensor (e.g., [28, 28] for image, [10] for vector)
  final List<int> shape;

  /// Encryption scheme used ('bfv', 'ckks', or 'tfhe')
  final String scheme;

  /// Noise budget remaining (for BFV/CKKS)
  final int? noiseBudget;

  /// Scale factor (for CKKS)
  final double? scale;

  /// Timestamp when tensor was encrypted
  final DateTime timestamp;

  EncryptedTensor({
    required this.id,
    required this.ciphertext,
    required this.shape,
    required this.scheme,
    this.noiseBudget,
    this.scale,
    required this.timestamp,
  });

  /// Create EncryptedTensor from a map (received from platform channel)
  factory EncryptedTensor.fromMap(Map<String, dynamic> map) {
    return EncryptedTensor(
      id: map['id'] as String,
      ciphertext: map['ciphertext'] as String,
      shape: List<int>.from(map['shape'] ?? []),
      scheme: map['scheme'] as String,
      noiseBudget: map['noiseBudget'] as int?,
      scale: map['scale'] as double?,
      timestamp: DateTime.fromMillisecondsSinceEpoch(
        map['timestamp'] as int? ?? DateTime.now().millisecondsSinceEpoch,
      ),
    );
  }

  /// Convert EncryptedTensor to map for platform channel
  Map<String, dynamic> toMap() {
    return {
      'id': id,
      'ciphertext': ciphertext,
      'shape': shape,
      'scheme': scheme,
      'noiseBudget': noiseBudget,
      'scale': scale,
      'timestamp': timestamp.millisecondsSinceEpoch,
    };
  }

  /// Get total number of elements in the tensor
  int get size {
    if (shape.isEmpty) return 0;
    return shape.reduce((a, b) => a * b);
  }

  /// Get number of dimensions
  int get dimensions => shape.length;

  /// Check if tensor is a scalar (single value)
  bool get isScalar => shape.isEmpty || (shape.length == 1 && shape[0] == 1);

  /// Check if tensor is a vector (1D)
  bool get isVector => shape.length == 1;

  /// Check if tensor is a matrix (2D)
  bool get isMatrix => shape.length == 2;

  /// Check if noise budget is critically low
  bool get isNoiseCritical {
    if (noiseBudget == null) return false;
    return noiseBudget! < 20; // Typically need to relinearize/rescale below 20 bits
  }

  @override
  String toString() {
    return 'EncryptedTensor(id: $id, shape: $shape, scheme: $scheme, '
        'noiseBudget: ${noiseBudget ?? 'N/A'})';
  }

  @override
  bool operator ==(Object other) {
    if (identical(this, other)) return true;
    return other is EncryptedTensor &&
        other.id == id &&
        other.ciphertext == ciphertext &&
        _listEquals(other.shape, shape);
  }

  bool _listEquals(List<int> a, List<int> b) {
    if (a.length != b.length) return false;
    for (int i = 0; i < a.length; i++) {
      if (a[i] != b[i]) return false;
    }
    return true;
  }

  @override
  int get hashCode {
    return id.hashCode ^ ciphertext.hashCode ^ shape.hashCode;
  }
}

# Secure Key Storage Guide

## Overview

Cryptographic keys are the foundation of security in homomorphic encryption. This guide provides best practices for securely storing and managing encryption keys in production applications.

## ⚠️ Security Requirements

**CRITICAL**: Never store keys in:
- Plain text files
- SharedPreferences
- Application databases without encryption
- Version control (Git, etc.)
- Application memory without protection

## Recommended Solutions

### Option 1: flutter_secure_storage (Recommended for Most Apps)

Uses Android Keystore for hardware-backed encryption on supported devices.

#### Installation

```yaml
dependencies:
  flutter_secure_storage: ^9.0.0
```

#### Implementation

```dart
import 'package:flutter_secure_storage/flutter_secure_storage.dart';
import 'package:acondevicehomoinfer/acondevicehomoinfer.dart';

class SecureKeyManager {
  final _storage = const FlutterSecureStorage(
    aOptions: AndroidOptions(
      encryptedSharedPreferences: true,
      keyCipherAlgorithm: KeyCipherAlgorithm.RSA_ECB_OAEPwithSHA_256andMGF1Padding,
      storageCipherAlgorithm: StorageCipherAlgorithm.AES_GCM_NoPadding,
    ),
  );
  
  // Key identifiers
  static const String _publicKeyId = 'seal_public_key';
  static const String _secretKeyId = 'seal_secret_key';
  static const String _relinKeysId = 'seal_relin_keys';
  static const String _galoisKeysId = 'seal_galois_keys';
  
  /// Generate and securely store encryption keys
  Future<void> generateAndStoreKeys() async {
    // Generate keys using the library
    final keys = await HomomorphicEncryption.generateKeys(
      scheme: EncryptionScheme.CKKS,
      polyModulusDegree: 8192,
      plaintextModulus: 0, // Not used for CKKS
    );
    
    // Store each key component securely
    await _storage.write(key: _publicKeyId, value: keys['publicKey']);
    await _storage.write(key: _secretKeyId, value: keys['secretKey']);
    await _storage.write(key: _relinKeysId, value: keys['relinKeys']);
    await _storage.write(key: _galoisKeysId, value: keys['galoisKeys']);
    
    print('Keys generated and stored securely');
  }
  
  /// Load stored keys
  Future<Map<String, String>> loadKeys() async {
    final publicKey = await _storage.read(key: _publicKeyId);
    final secretKey = await _storage.read(key: _secretKeyId);
    final relinKeys = await _storage.read(key: _relinKeysId);
    final galoisKeys = await _storage.read(key: _galoisKeysId);
    
    if (publicKey == null || secretKey == null) {
      throw Exception('Keys not found. Generate keys first.');
    }
    
    return {
      'publicKey': publicKey,
      'secretKey': secretKey,
      'relinKeys': relinKeys ?? '',
      'galoisKeys': galoisKeys ?? '',
    };
  }
  
  /// Check if keys exist
  Future<bool> hasKeys() async {
    final publicKey = await _storage.read(key: _publicKeyId);
    return publicKey != null;
  }
  
  /// Delete all stored keys (use with caution!)
  Future<void> deleteKeys() async {
    await _storage.delete(key: _publicKeyId);
    await _storage.delete(key: _secretKeyId);
    await _storage.delete(key: _relinKeysId);
    await _storage.delete(key: _galoisKeysId);
    print('All keys deleted');
  }
  
  /// Encrypt data using stored keys
  Future<EncryptedTensor> encryptWithStoredKeys(
    List<List<double>> data,
    List<int> shape,
  ) async {
    final keys = await loadKeys();
    
    return await HomomorphicEncryption.encrypt(
      data: data,
      shape: shape,
      publicKey: keys['publicKey']!,
      scheme: EncryptionScheme.CKKS,
    );
  }
  
  /// Decrypt data using stored keys
  Future<List<List<double>>> decryptWithStoredKeys(
    EncryptedTensor encryptedTensor,
  ) async {
    final keys = await loadKeys();
    
    return await HomomorphicEncryption.decrypt(
      encryptedTensor: encryptedTensor,
      secretKey: keys['secretKey']!,
      scheme: EncryptionScheme.CKKS,
    );
  }
}
```

#### Usage Example

```dart
void main() async {
  final keyManager = SecureKeyManager();
  
  // First time: generate and store keys
  if (!await keyManager.hasKeys()) {
    await keyManager.generateAndStoreKeys();
  }
  
  // Encrypt data
  final encrypted = await keyManager.encryptWithStoredKeys(
    [[1.0, 2.0, 3.0]],
    [1, 3],
  );
  
  // Decrypt data
  final decrypted = await keyManager.decryptWithStoredKeys(encrypted);
  print('Decrypted: $decrypted');
}
```

### Option 2: Android Keystore (Direct JNI Integration)

For maximum security on Android, use the hardware-backed Android Keystore directly.

#### Key Features
- Hardware-backed key storage on supported devices
- Keys never leave secure hardware
- Biometric authentication support
- Tamper-resistant

#### Implementation Steps

1. **Generate encryption key in Keystore**:
```kotlin
// In your Android code (MainActivity.kt)
import android.security.keystore.KeyGenParameterSpec
import android.security.keystore.KeyProperties
import java.security.KeyStore
import javax.crypto.KeyGenerator

fun generateKeystoreKey() {
    val keyGenerator = KeyGenerator.getInstance(
        KeyProperties.KEY_ALGORITHM_AES,
        "AndroidKeyStore"
    )
    
    val keyGenParameterSpec = KeyGenParameterSpec.Builder(
        "seal_encryption_key",
        KeyProperties.PURPOSE_ENCRYPT or KeyProperties.PURPOSE_DECRYPT
    )
        .setBlockModes(KeyProperties.BLOCK_MODE_GCM)
        .setEncryptionPaddings(KeyProperties.ENCRYPTION_PADDING_NONE)
        .setUserAuthenticationRequired(true) // Require biometric/PIN
        .setUserAuthenticationValidityDurationSeconds(30)
        .build()
    
    keyGenerator.init(keyGenParameterSpec)
    keyGenerator.generateKey()
}
```

2. **Encrypt SEAL keys with Keystore key**:
```kotlin
import javax.crypto.Cipher
import javax.crypto.spec.GCMParameterSpec

fun encryptSealKey(sealKey: ByteArray): ByteArray {
    val keyStore = KeyStore.getInstance("AndroidKeyStore")
    keyStore.load(null)
    
    val secretKey = keyStore.getKey("seal_encryption_key", null)
    val cipher = Cipher.getInstance("AES/GCM/NoPadding")
    cipher.init(Cipher.ENCRYPT_MODE, secretKey)
    
    val encryptedKey = cipher.doFinal(sealKey)
    val iv = cipher.iv
    
    // Store both IV and encrypted key
    return iv + encryptedKey
}
```

### Option 3: Cloud Key Management (Enterprise)

For enterprise applications, consider using cloud KMS services:

#### AWS KMS Integration

```dart
import 'package:aws_kms/aws_kms.dart';

class AWSKeyManager {
  final KMSClient _kms = KMSClient(region: 'us-east-1');
  
  Future<String> encryptKey(String keyData) async {
    final result = await _kms.encrypt(
      keyId: 'arn:aws:kms:us-east-1:123456789:key/abcd-1234',
      plaintext: keyData,
    );
    return result.ciphertextBlob!;
  }
  
  Future<String> decryptKey(String encryptedKey) async {
    final result = await _kms.decrypt(
      ciphertextBlob: encryptedKey,
    );
    return result.plaintext!;
  }
}
```

## Key Rotation Best Practices

### When to Rotate Keys
- Every 90 days (recommended)
- After suspected compromise
- When employee with key access leaves
- After major security incidents

### Rotation Strategy

```dart
class KeyRotationManager {
  final SecureKeyManager _keyManager;
  
  KeyRotationManager(this._keyManager);
  
  /// Rotate keys while re-encrypting existing data
  Future<void> rotateKeys(List<EncryptedTensor> existingData) async {
    // 1. Load old keys
    final oldKeys = await _keyManager.loadKeys();
    
    // 2. Decrypt all data with old keys
    final decryptedData = <List<List<double>>>[];
    for (final encrypted in existingData) {
      final decrypted = await HomomorphicEncryption.decrypt(
        encryptedTensor: encrypted,
        secretKey: oldKeys['secretKey']!,
        scheme: EncryptionScheme.CKKS,
      );
      decryptedData.add(decrypted);
    }
    
    // 3. Generate new keys
    await _keyManager.deleteKeys();
    await _keyManager.generateAndStoreKeys();
    
    // 4. Re-encrypt all data with new keys
    final newKeys = await _keyManager.loadKeys();
    for (int i = 0; i < decryptedData.length; i++) {
      final reEncrypted = await HomomorphicEncryption.encrypt(
        data: decryptedData[i],
        shape: existingData[i].shape,
        publicKey: newKeys['publicKey']!,
        scheme: EncryptionScheme.CKKS,
      );
      // Store re-encrypted data
    }
    
    print('Key rotation completed successfully');
  }
}
```

## Security Checklist

- [ ] **Use flutter_secure_storage or Android Keystore** - Never plain text
- [ ] **Enable biometric authentication** - Require user presence for key access
- [ ] **Implement key rotation** - Rotate keys every 90 days
- [ ] **Secure key transmission** - Use TLS 1.3+ for network transfer
- [ ] **Audit key access** - Log all key operations
- [ ] **Test key recovery** - Ensure backup/recovery procedures work
- [ ] **Encrypt key backups** - Never store unencrypted backups
- [ ] **Limit key scope** - Use different keys for different data types
- [ ] **Monitor for tampering** - Detect unauthorized key access attempts
- [ ] **Document key lifecycle** - Maintain key management procedures

## Compliance Considerations

### GDPR (Europe)
- Ensure keys can be securely deleted for "right to be forgotten"
- Implement key escrow for data recovery
- Document key management procedures

### HIPAA (Healthcare)
- Use FIPS 140-2 Level 2+ certified key storage
- Implement audit trails for all key operations
- Regular security assessments

### PCI-DSS (Payment Cards)
- Separate key management from application logic
- Implement dual control for key access
- Annual penetration testing

## Troubleshooting

### "Keys not found" Error
```dart
if (!await keyManager.hasKeys()) {
  print('Keys not found. Generating new keys...');
  await keyManager.generateAndStoreKeys();
}
```

### Keystore Not Available
```dart
try {
  await keyManager.generateAndStoreKeys();
} catch (e) {
  if (e.toString().contains('AndroidKeyStore')) {
    print('Hardware keystore not available. Using software fallback.');
    // Implement software-based encryption
  }
}
```

### Biometric Authentication Failed
```dart
import 'package:local_auth/local_auth.dart';

final auth = LocalAuthentication();
final canAuth = await auth.canCheckBiometrics;

if (canAuth) {
  final authenticated = await auth.authenticate(
    localizedReason: 'Authenticate to access encryption keys',
  );
  if (authenticated) {
    final keys = await keyManager.loadKeys();
  }
}
```

## Additional Resources

- [Microsoft SEAL Documentation](https://github.com/microsoft/SEAL)
- [Android Keystore System](https://developer.android.com/training/articles/keystore)
- [OWASP Mobile Security](https://owasp.org/www-project-mobile-security/)
- [NIST Cryptographic Standards](https://csrc.nist.gov/projects/cryptographic-standards-and-guidelines)

## Support

For security questions or vulnerability reports:
- Email: activecircuitry@gmail.com
- **DO NOT** post security issues on public issue trackers

/// Active Circuitry On Device Homomorphic Inference Library
///
/// A Flutter plugin providing zero-knowledge proof generators (Groth16, PLONK)
/// and on-device homomorphic inference capabilities for Android devices.
///
/// Author: Zeng Han Jun
/// Developer: Active Circuitry Private Ltd.
/// Contact: activecircuitry@gmail.com
library acondevicehomoinfer;

export 'src/acondevicehomoinfer_platform.dart';
export 'src/zkp/groth16.dart';
export 'src/zkp/plonk.dart';
export 'src/homomorphic/encryption.dart';
export 'src/homomorphic/inference.dart';
export 'src/models/zkp_proof.dart';
export 'src/models/encrypted_tensor.dart';

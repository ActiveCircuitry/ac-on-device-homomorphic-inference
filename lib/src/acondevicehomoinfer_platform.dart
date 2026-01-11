import 'package:flutter/foundation.dart';
import 'package:flutter/services.dart';
import 'package:plugin_platform_interface/plugin_platform_interface.dart';

/// Platform interface for Active Circuitry On Device Homomorphic Inference Library
abstract class AcondevicehomoinferPlatform extends PlatformInterface {
  AcondevicehomoinferPlatform() : super(token: _token);

  static final Object _token = Object();
  static AcondevicehomoinferPlatform _instance = MethodChannelAcondevicehomoinfer();

  static AcondevicehomoinferPlatform get instance => _instance;

  static set instance(AcondevicehomoinferPlatform instance) {
    PlatformInterface.verifyToken(instance, _token);
    _instance = instance;
  }

  /// Initialize the native library
  Future<bool> initialize() {
    throw UnimplementedError('initialize() has not been implemented.');
  }

  /// Get library version
  Future<String> getVersion() {
    throw UnimplementedError('getVersion() has not been implemented.');
  }

  /// Check if device supports required cryptographic operations
  Future<bool> isDeviceSupported() {
    throw UnimplementedError('isDeviceSupported() has not been implemented.');
  }
}

/// Method channel implementation of AcondevicehomoinferPlatform
class MethodChannelAcondevicehomoinfer extends AcondevicehomoinferPlatform {
  @visibleForTesting
  final methodChannel = const MethodChannel('acondevicehomoinfer');

  @override
  Future<bool> initialize() async {
    final result = await methodChannel.invokeMethod<bool>('initialize');
    return result ?? false;
  }

  @override
  Future<String> getVersion() async {
    final version = await methodChannel.invokeMethod<String>('getVersion');
    return version ?? 'unknown';
  }

  @override
  Future<bool> isDeviceSupported() async {
    final supported = await methodChannel.invokeMethod<bool>('isDeviceSupported');
    return supported ?? false;
  }
}

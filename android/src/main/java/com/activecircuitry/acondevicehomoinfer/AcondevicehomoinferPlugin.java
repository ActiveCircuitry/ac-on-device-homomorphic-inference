package com.activecircuitry.acondevicehomoinfer;

import androidx.annotation.NonNull;
import io.flutter.embedding.engine.plugins.FlutterPlugin;
import io.flutter.plugin.common.MethodCall;
import io.flutter.plugin.common.MethodChannel;
import io.flutter.plugin.common.MethodChannel.MethodCallHandler;
import io.flutter.plugin.common.MethodChannel.Result;

/**
 * Active Circuitry On Device Homomorphic Inference Plugin
 * 
 * Provides zero-knowledge proof generation and homomorphic inference
 * capabilities for Flutter applications on Android.
 * 
 * @author Zeng Han Jun
 * @company Active Circuitry Private Ltd.
 * @contact activecircuitry@gmail.com
 */
public class AcondevicehomoinferPlugin implements FlutterPlugin, MethodCallHandler {
  private static final String TAG = "AcondevicehomoinferPlugin";
  private static final String CHANNEL_NAME = "acondevicehomoinfer";
  private static final String GROTH16_CHANNEL = "acondevicehomoinfer/groth16";
  private static final String PLONK_CHANNEL = "acondevicehomoinfer/plonk";
  private static final String HOMOMORPHIC_CHANNEL = "acondevicehomoinfer/homomorphic";
  private static final String INFERENCE_CHANNEL = "acondevicehomoinfer/inference";

  private MethodChannel channel;
  private MethodChannel groth16Channel;
  private MethodChannel plonkChannel;
  private MethodChannel homomorphicChannel;
  private MethodChannel inferenceChannel;

  // Load native library
  static {
    System.loadLibrary("acondevicehomoinfer");
  }

  @Override
  public void onAttachedToEngine(@NonNull FlutterPluginBinding flutterPluginBinding) {
    // Main channel
    channel = new MethodChannel(flutterPluginBinding.getBinaryMessenger(), CHANNEL_NAME);
    channel.setMethodCallHandler(this);

    // Groth16 channel
    groth16Channel = new MethodChannel(flutterPluginBinding.getBinaryMessenger(), GROTH16_CHANNEL);
    groth16Channel.setMethodCallHandler(new Groth16MethodHandler());

    // PLONK channel
    plonkChannel = new MethodChannel(flutterPluginBinding.getBinaryMessenger(), PLONK_CHANNEL);
    plonkChannel.setMethodCallHandler(new PlonkMethodHandler());

    // Homomorphic encryption channel
    homomorphicChannel = new MethodChannel(flutterPluginBinding.getBinaryMessenger(), HOMOMORPHIC_CHANNEL);
    homomorphicChannel.setMethodCallHandler(new HomomorphicMethodHandler());

    // Inference channel
    inferenceChannel = new MethodChannel(flutterPluginBinding.getBinaryMessenger(), INFERENCE_CHANNEL);
    inferenceChannel.setMethodCallHandler(new InferenceMethodHandler());
  }

  @Override
  public void onMethodCall(@NonNull MethodCall call, @NonNull Result result) {
    switch (call.method) {
      case "initialize":
        boolean initialized = nativeInitialize();
        result.success(initialized);
        break;
      case "getVersion":
        String version = nativeGetVersion();
        result.success(version);
        break;
      case "isDeviceSupported":
        boolean supported = nativeIsDeviceSupported();
        result.success(supported);
        break;
      default:
        result.notImplemented();
        break;
    }
  }

  @Override
  public void onDetachedFromEngine(@NonNull FlutterPluginBinding binding) {
    channel.setMethodCallHandler(null);
    groth16Channel.setMethodCallHandler(null);
    plonkChannel.setMethodCallHandler(null);
    homomorphicChannel.setMethodCallHandler(null);
    inferenceChannel.setMethodCallHandler(null);
  }

  // Native method declarations
  private native boolean nativeInitialize();
  private native String nativeGetVersion();
  private native boolean nativeIsDeviceSupported();
}

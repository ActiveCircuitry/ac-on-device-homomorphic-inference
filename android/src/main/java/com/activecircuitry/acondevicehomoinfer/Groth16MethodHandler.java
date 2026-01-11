package com.activecircuitry.acondevicehomoinfer;

import androidx.annotation.NonNull;
import io.flutter.plugin.common.MethodCall;
import io.flutter.plugin.common.MethodChannel;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * Handler for Groth16 zkSNARK operations
 */
public class Groth16MethodHandler implements MethodChannel.MethodCallHandler {

  @Override
  public void onMethodCall(@NonNull MethodCall call, @NonNull MethodChannel.Result result) {
    try {
      switch (call.method) {
        case "setup":
          String circuitPath = call.argument("circuitPath");
          Map<String, String> keys = nativeGroth16Setup(circuitPath);
          result.success(keys);
          break;

        case "prove":
          String provingKey = call.argument("provingKey");
          List<String> publicInputs = call.argument("publicInputs");
          List<String> privateInputs = call.argument("privateInputs");
          Map<String, Object> proof = nativeGroth16Prove(
              provingKey,
              publicInputs.toArray(new String[0]),
              privateInputs.toArray(new String[0])
          );
          result.success(proof);
          break;

        case "verify":
          String verificationKey = call.argument("verificationKey");
          Map<String, Object> proofData = call.argument("proof");
          List<String> publicInputsVerify = call.argument("publicInputs");
          boolean isValid = nativeGroth16Verify(
              verificationKey,
              proofData,
              publicInputsVerify.toArray(new String[0])
          );
          result.success(isValid);
          break;

        case "exportProvingKey":
          String keyId = call.argument("keyId");
          String exportedKey = nativeGroth16ExportProvingKey(keyId);
          result.success(exportedKey);
          break;

        case "importProvingKey":
          String keyData = call.argument("keyData");
          String importedKeyId = nativeGroth16ImportProvingKey(keyData);
          result.success(importedKeyId);
          break;

        default:
          result.notImplemented();
          break;
      }
    } catch (Exception e) {
      result.error("GROTH16_ERROR", e.getMessage(), null);
    }
  }

  // Native method declarations for Groth16
  private native Map<String, String> nativeGroth16Setup(String circuitPath);
  private native Map<String, Object> nativeGroth16Prove(String provingKey, String[] publicInputs, String[] privateInputs);
  private native boolean nativeGroth16Verify(String verificationKey, Map<String, Object> proof, String[] publicInputs);
  private native String nativeGroth16ExportProvingKey(String keyId);
  private native String nativeGroth16ImportProvingKey(String keyData);
}

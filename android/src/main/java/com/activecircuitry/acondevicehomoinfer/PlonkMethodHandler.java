package com.activecircuitry.acondevicehomoinfer;

import androidx.annotation.NonNull;
import io.flutter.plugin.common.MethodCall;
import io.flutter.plugin.common.MethodChannel;
import java.util.List;
import java.util.Map;

/**
 * Handler for PLONK zkSNARK operations
 */
public class PlonkMethodHandler implements MethodChannel.MethodCallHandler {

  @Override
  public void onMethodCall(@NonNull MethodCall call, @NonNull MethodChannel.Result result) {
    try {
      switch (call.method) {
        case "universalSetup":
          int maxConstraints = call.argument("maxConstraints");
          String setupId = nativePlonkUniversalSetup(maxConstraints);
          result.success(setupId);
          break;

        case "compileCircuit":
          String setupId = call.argument("setupId");
          String circuitPath = call.argument("circuitPath");
          String circuitId = nativePlonkCompileCircuit(setupId, circuitPath);
          result.success(circuitId);
          break;

        case "prove":
          String setupIdProve = call.argument("setupId");
          String circuitId = call.argument("circuitId");
          List<String> publicInputs = call.argument("publicInputs");
          List<String> privateInputs = call.argument("privateInputs");
          Map<String, Object> proof = nativePlonkProve(
              setupIdProve,
              circuitId,
              publicInputs.toArray(new String[0]),
              privateInputs.toArray(new String[0])
          );
          result.success(proof);
          break;

        case "verify":
          String verificationKey = call.argument("verificationKey");
          Map<String, Object> proof = call.argument("proof");
          List<String> publicInputsVerify = call.argument("publicInputs");
          boolean isValid = nativePlonkVerify(
              verificationKey,
              proof,
              publicInputsVerify.toArray(new String[0])
          );
          result.success(isValid);
          break;

        case "createCustomGate":
          String gateType = call.argument("gateType");
          Map<String, Object> parameters = call.argument("parameters");
          String gateId = nativePlonkCreateCustomGate(gateType, parameters);
          result.success(gateId);
          break;

        case "addLookupTable":
          List<List<String>> tableData = call.argument("tableData");
          String tableId = nativePlonkAddLookupTable(tableData);
          result.success(tableId);
          break;

        default:
          result.notImplemented();
          break;
      }
    } catch (Exception e) {
      result.error("PLONK_ERROR", e.getMessage(), null);
    }
  }

  // Native method declarations for PLONK
  private native String nativePlonkUniversalSetup(int maxConstraints);
  private native String nativePlonkCompileCircuit(String setupId, String circuitPath);
  private native Map<String, Object> nativePlonkProve(String setupId, String circuitId, String[] publicInputs, String[] privateInputs);
  private native boolean nativePlonkVerify(String verificationKey, Map<String, Object> proof, String[] publicInputs);
  private native String nativePlonkCreateCustomGate(String gateType, Map<String, Object> parameters);
  private native String nativePlonkAddLookupTable(List<List<String>> tableData);
}

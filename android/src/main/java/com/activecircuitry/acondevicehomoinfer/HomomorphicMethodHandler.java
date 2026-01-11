package com.activecircuitry.acondevicehomoinfer;

import androidx.annotation.NonNull;
import io.flutter.plugin.common.MethodCall;
import io.flutter.plugin.common.MethodChannel;
import java.util.List;
import java.util.Map;

/**
 * Handler for Homomorphic Encryption operations
 */
public class HomomorphicMethodHandler implements MethodChannel.MethodCallHandler {

  @Override
  public void onMethodCall(@NonNull MethodCall call, @NonNull MethodChannel.Result result) {
    try {
      switch (call.method) {
        case "generateKeys":
          String scheme = call.argument("scheme");
          int securityLevel = call.argument("securityLevel");
          int polyModulusDegree = call.argument("polyModulusDegree");
          Map<String, String> keys = nativeGenerateKeys(scheme, securityLevel, polyModulusDegree);
          result.success(keys);
          break;

        case "encrypt":
          String publicKey = call.argument("publicKey");
          List<Double> data = call.argument("data");
          List<Integer> shape = call.argument("shape");
          Map<String, Object> encrypted = nativeEncrypt(
              publicKey,
              toDoubleArray(data),
              toIntArray(shape)
          );
          result.success(encrypted);
          break;

        case "decrypt":
          String secretKey = call.argument("secretKey");
          Map<String, Object> encryptedData = call.argument("encryptedData");
          double[] decrypted = nativeDecrypt(secretKey, encryptedData);
          result.success(toDoubleList(decrypted));
          break;

        case "add":
          Map<String, Object> tensor1 = call.argument("tensor1");
          Map<String, Object> tensor2 = call.argument("tensor2");
          Map<String, Object> resultTensor = nativeAdd(tensor1, tensor2);
          result.success(resultTensor);
          break;

        case "multiply":
          Map<String, Object> tensor1Mul = call.argument("tensor1");
          Map<String, Object> tensor2Mul = call.argument("tensor2");
          String relinKey = call.argument("relinKey");
          Map<String, Object> resultMul = nativeMultiply(tensor1Mul, tensor2Mul, relinKey);
          result.success(resultMul);
          break;

        case "multiplyPlain":
          Map<String, Object> tensor = call.argument("tensor");
          double scalar = call.argument("scalar");
          Map<String, Object> resultPlain = nativeMultiplyPlain(tensor, scalar);
          result.success(resultPlain);
          break;

        case "rotate":
          Map<String, Object> tensorRot = call.argument("tensor");
          int steps = call.argument("steps");
          String galoisKey = call.argument("galoisKey");
          Map<String, Object> rotated = nativeRotate(tensorRot, steps, galoisKey);
          result.success(rotated);
          break;

        case "relinearize":
          Map<String, Object> tensorRelin = call.argument("tensor");
          String relinKeyRelin = call.argument("relinKey");
          Map<String, Object> relinearized = nativeRelinearize(tensorRelin, relinKeyRelin);
          result.success(relinearized);
          break;

        case "exportPublicKey":
          String keyId = call.argument("keyId");
          String exportedKey = nativeExportPublicKey(keyId);
          result.success(exportedKey);
          break;

        case "importPublicKey":
          String keyData = call.argument("keyData");
          String importedKeyId = nativeImportPublicKey(keyData);
          result.success(importedKeyId);
          break;

        default:
          result.notImplemented();
          break;
      }
    } catch (Exception e) {
      result.error("HOMOMORPHIC_ERROR", e.getMessage(), null);
    }
  }

  // Helper methods to convert between Java and native types
  private double[] toDoubleArray(List<Double> list) {
    double[] array = new double[list.size()];
    for (int i = 0; i < list.size(); i++) {
      array[i] = list.get(i);
    }
    return array;
  }

  private int[] toIntArray(List<Integer> list) {
    int[] array = new int[list.size()];
    for (int i = 0; i < list.size(); i++) {
      array[i] = list.get(i);
    }
    return array;
  }

  private List<Double> toDoubleList(double[] array) {
    List<Double> list = new java.util.ArrayList<>();
    for (double value : array) {
      list.add(value);
    }
    return list;
  }

  // Native method declarations
  private native Map<String, String> nativeGenerateKeys(String scheme, int securityLevel, int polyModulusDegree);
  private native Map<String, Object> nativeEncrypt(String publicKey, double[] data, int[] shape);
  private native double[] nativeDecrypt(String secretKey, Map<String, Object> encryptedData);
  private native Map<String, Object> nativeAdd(Map<String, Object> tensor1, Map<String, Object> tensor2);
  private native Map<String, Object> nativeMultiply(Map<String, Object> tensor1, Map<String, Object> tensor2, String relinKey);
  private native Map<String, Object> nativeMultiplyPlain(Map<String, Object> tensor, double scalar);
  private native Map<String, Object> nativeRotate(Map<String, Object> tensor, int steps, String galoisKey);
  private native Map<String, Object> nativeRelinearize(Map<String, Object> tensor, String relinKey);
  private native String nativeExportPublicKey(String keyId);
  private native String nativeImportPublicKey(String keyData);
}

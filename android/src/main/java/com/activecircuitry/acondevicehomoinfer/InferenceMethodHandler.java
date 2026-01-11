package com.activecircuitry.acondevicehomoinfer;

import androidx.annotation.NonNull;
import io.flutter.plugin.common.MethodCall;
import io.flutter.plugin.common.MethodChannel;
import java.util.ArrayList;
import java.util.List;
import java.util.Map;

/**
 * Handler for Homomorphic Inference operations
 */
public class InferenceMethodHandler implements MethodChannel.MethodCallHandler {

  @Override
  public void onMethodCall(@NonNull MethodCall call, @NonNull MethodChannel.Result result) {
    try {
      switch (call.method) {
        case "loadModel":
          String modelPath = call.argument("modelPath");
          String scheme = call.argument("scheme");
          String modelId = nativeLoadModel(modelPath, scheme);
          result.success(modelId);
          break;

        case "infer":
          String modelId = call.argument("modelId");
          Map<String, Object> input = call.argument("input");
          String publicKey = call.argument("publicKey");
          String relinKey = call.argument("relinKey");
          Map<String, Object> output = nativeInfer(modelId, input, publicKey, relinKey);
          result.success(output);
          break;

        case "inferBatch":
          String modelIdBatch = call.argument("modelId");
          List<Map<String, Object>> inputs = call.argument("inputs");
          String publicKeyBatch = call.argument("publicKey");
          String relinKeyBatch = call.argument("relinKey");
          List<Map<String, Object>> outputs = nativeInferBatch(
              modelIdBatch,
              inputs,
              publicKeyBatch,
              relinKeyBatch
          );
          result.success(outputs);
          break;

        case "conv2d":
          Map<String, Object> inputConv = call.argument("input");
          List<Double> kernelWeights = call.argument("kernelWeights");
          List<Double> bias = call.argument("bias");
          int stride = call.argument("stride");
          String padding = call.argument("padding");
          Map<String, Object> convResult = nativeConv2d(
              inputConv,
              toDoubleArray(kernelWeights),
              bias != null ? toDoubleArray(bias) : null,
              stride,
              padding
          );
          result.success(convResult);
          break;

        case "dense":
          Map<String, Object> inputDense = call.argument("input");
          List<Double> weights = call.argument("weights");
          List<Double> biasDense = call.argument("bias");
          Map<String, Object> denseResult = nativeDense(
              inputDense,
              toDoubleArray(weights),
              biasDense != null ? toDoubleArray(biasDense) : null
          );
          result.success(denseResult);
          break;

        case "activation":
          Map<String, Object> inputAct = call.argument("input");
          String activationType = call.argument("activationType");
          List<Double> coefficients = call.argument("coefficients");
          Map<String, Object> actResult = nativeActivation(
              inputAct,
              activationType,
              coefficients != null ? toDoubleArray(coefficients) : null
          );
          result.success(actResult);
          break;

        case "averagePooling":
          Map<String, Object> inputPool = call.argument("input");
          int poolSize = call.argument("poolSize");
          int stridePool = call.argument("stride");
          Map<String, Object> poolResult = nativeAveragePooling(inputPool, poolSize, stridePool);
          result.success(poolResult);
          break;

        case "getModelInfo":
          String modelIdInfo = call.argument("modelId");
          Map<String, Object> info = nativeGetModelInfo(modelIdInfo);
          result.success(info);
          break;

        case "unloadModel":
          String modelIdUnload = call.argument("modelId");
          boolean unloaded = nativeUnloadModel(modelIdUnload);
          result.success(unloaded);
          break;

        case "getPerformanceMetrics":
          Map<String, Object> metrics = nativeGetPerformanceMetrics();
          result.success(metrics);
          break;

        default:
          result.notImplemented();
          break;
      }
    } catch (Exception e) {
      result.error("INFERENCE_ERROR", e.getMessage(), null);
    }
  }

  private double[] toDoubleArray(List<Double> list) {
    if (list == null) return null;
    double[] array = new double[list.size()];
    for (int i = 0; i < list.size(); i++) {
      array[i] = list.get(i);
    }
    return array;
  }

  // Native method declarations
  private native String nativeLoadModel(String modelPath, String scheme);
  private native Map<String, Object> nativeInfer(String modelId, Map<String, Object> input, String publicKey, String relinKey);
  private native List<Map<String, Object>> nativeInferBatch(String modelId, List<Map<String, Object>> inputs, String publicKey, String relinKey);
  private native Map<String, Object> nativeConv2d(Map<String, Object> input, double[] kernelWeights, double[] bias, int stride, String padding);
  private native Map<String, Object> nativeDense(Map<String, Object> input, double[] weights, double[] bias);
  private native Map<String, Object> nativeActivation(Map<String, Object> input, String activationType, double[] coefficients);
  private native Map<String, Object> nativeAveragePooling(Map<String, Object> input, int poolSize, int stride);
  private native Map<String, Object> nativeGetModelInfo(String modelId);
  private native boolean nativeUnloadModel(String modelId);
  private native Map<String, Object> nativeGetPerformanceMetrics();
}

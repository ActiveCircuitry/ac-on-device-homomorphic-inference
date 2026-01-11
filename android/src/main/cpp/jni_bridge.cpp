/*
 * JNI Bridge for Active Circuitry On Device Homomorphic Inference Library
 * 
 * Connects Java/Kotlin Android code with C++ native implementation
 * 
 * Author: Zeng Han Jun
 * Company: Active Circuitry Private Ltd.
 * Contact: activecircuitry@gmail.com
 */

#include <jni.h>
#include "acondevicehomoinfer.h"
#include <string>
#include <vector>

// Helper functions to convert between JNI and C++ types
namespace jni_utils {

std::string jstringToString(JNIEnv* env, jstring jstr) {
    if (!jstr) return "";
    const char* chars = env->GetStringUTFChars(jstr, nullptr);
    std::string result(chars);
    env->ReleaseStringUTFChars(jstr, chars);
    return result;
}

jstring stringToJstring(JNIEnv* env, const std::string& str) {
    return env->NewStringUTF(str.c_str());
}

std::vector<std::string> jstringArrayToVector(JNIEnv* env, jobjectArray array) {
    std::vector<std::string> result;
    if (!array) return result;
    
    jsize length = env->GetArrayLength(array);
    for (jsize i = 0; i < length; i++) {
        jstring jstr = (jstring)env->GetObjectArrayElement(array, i);
        result.push_back(jstringToString(env, jstr));
        env->DeleteLocalRef(jstr);
    }
    return result;
}

std::vector<double> jdoubleArrayToVector(JNIEnv* env, jdoubleArray array) {
    std::vector<double> result;
    if (!array) return result;
    
    jsize length = env->GetArrayLength(array);
    jdouble* elements = env->GetDoubleArrayElements(array, nullptr);
    result.assign(elements, elements + length);
    env->ReleaseDoubleArrayElements(array, elements, JNI_ABORT);
    return result;
}

std::vector<int> jintArrayToVector(JNIEnv* env, jintArray array) {
    std::vector<int> result;
    if (!array) return result;
    
    jsize length = env->GetArrayLength(array);
    jint* elements = env->GetIntArrayElements(array, nullptr);
    result.assign(elements, elements + length);
    env->ReleaseIntArrayElements(array, elements, JNI_ABORT);
    return result;
}

jobject createHashMap(JNIEnv* env) {
    jclass hashMapClass = env->FindClass("java/util/HashMap");
    jmethodID constructor = env->GetMethodID(hashMapClass, "<init>", "()V");
    return env->NewObject(hashMapClass, constructor);
}

void putStringInMap(JNIEnv* env, jobject map, const std::string& key, const std::string& value) {
    jclass hashMapClass = env->FindClass("java/util/HashMap");
    jmethodID putMethod = env->GetMethodID(hashMapClass, "put",
        "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");
    env->CallObjectMethod(map, putMethod,
        stringToJstring(env, key),
        stringToJstring(env, value));
}

void putIntInMap(JNIEnv* env, jobject map, const std::string& key, int value) {
    jclass hashMapClass = env->FindClass("java/util/HashMap");
    jclass integerClass = env->FindClass("java/lang/Integer");
    jmethodID putMethod = env->GetMethodID(hashMapClass, "put",
        "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");
    jmethodID intConstructor = env->GetMethodID(integerClass, "<init>", "(I)V");
    
    jobject integerObj = env->NewObject(integerClass, intConstructor, value);
    env->CallObjectMethod(map, putMethod, stringToJstring(env, key), integerObj);
}

void putLongInMap(JNIEnv* env, jobject map, const std::string& key, int64_t value) {
    jclass hashMapClass = env->FindClass("java/util/HashMap");
    jclass longClass = env->FindClass("java/lang/Long");
    jmethodID putMethod = env->GetMethodID(hashMapClass, "put",
        "(Ljava/lang/Object;Ljava/lang/Object;)Ljava/lang/Object;");
    jmethodID longConstructor = env->GetMethodID(longClass, "<init>", "(J)V");
    
    jobject longObj = env->NewObject(longClass, longConstructor, (jlong)value);
    env->CallObjectMethod(map, putMethod, stringToJstring(env, key), longObj);
}

} // namespace jni_utils

// ============================================================================
// Core Library JNI Functions
// ============================================================================

extern "C" JNIEXPORT jboolean JNICALL
Java_com_activecircuitry_acondevicehomoinfer_AcondevicehomoinferPlugin_nativeInitialize(
    JNIEnv* env, jobject /* this */) {
    return acondevicehomoinfer::initialize() ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_AcondevicehomoinferPlugin_nativeGetVersion(
    JNIEnv* env, jobject /* this */) {
    std::string version = acondevicehomoinfer::getVersion();
    return jni_utils::stringToJstring(env, version);
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_activecircuitry_acondevicehomoinfer_AcondevicehomoinferPlugin_nativeIsDeviceSupported(
    JNIEnv* env, jobject /* this */) {
    return acondevicehomoinfer::isDeviceSupported() ? JNI_TRUE : JNI_FALSE;
}

// ============================================================================
// Groth16 JNI Functions
// ============================================================================

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_Groth16MethodHandler_nativeGroth16Setup(
    JNIEnv* env, jobject /* this */, jstring circuitPath) {
    
    std::string path = jni_utils::jstringToString(env, circuitPath);
    auto [pk, vk] = acondevicehomoinfer::groth16::setup(path);
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "provingKey", pk.id);
    jni_utils::putStringInMap(env, result, "verificationKey", vk.id);
    
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_Groth16MethodHandler_nativeGroth16Prove(
    JNIEnv* env, jobject /* this */,
    jstring provingKeyId, jobjectArray publicInputs, jobjectArray privateInputs) {
    
    // TODO: Retrieve actual proving key from storage
    acondevicehomoinfer::groth16::ProvingKey pk;
    pk.id = jni_utils::jstringToString(env, provingKeyId);
    
    auto pubInputs = jni_utils::jstringArrayToVector(env, publicInputs);
    auto privInputs = jni_utils::jstringArrayToVector(env, privateInputs);
    
    auto proof = acondevicehomoinfer::groth16::prove(pk, pubInputs, privInputs);
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", proof.id);
    jni_utils::putStringInMap(env, result, "protocol", proof.protocol);
    jni_utils::putStringInMap(env, result, "proofData", 
        std::string(proof.proofData.begin(), proof.proofData.end()));
    jni_utils::putLongInMap(env, result, "timestamp", proof.timestamp);
    jni_utils::putIntInMap(env, result, "sizeBytes", proof.sizeBytes);
    
    return result;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_activecircuitry_acondevicehomoinfer_Groth16MethodHandler_nativeGroth16Verify(
    JNIEnv* env, jobject /* this */,
    jstring verificationKeyId, jobject proofMap, jobjectArray publicInputs) {
    
    // TODO: Retrieve actual verification key and parse proof from map
    acondevicehomoinfer::groth16::VerificationKey vk;
    vk.id = jni_utils::jstringToString(env, verificationKeyId);
    
    acondevicehomoinfer::groth16::Proof proof;
    // TODO: Parse proof from Java Map
    
    auto pubInputs = jni_utils::jstringArrayToVector(env, publicInputs);
    
    bool isValid = acondevicehomoinfer::groth16::verify(vk, proof, pubInputs);
    return isValid ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_Groth16MethodHandler_nativeGroth16ExportProvingKey(
    JNIEnv* env, jobject /* this */, jstring keyId) {
    // TODO: Implement key export
    return jni_utils::stringToJstring(env, "exported_key_placeholder");
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_Groth16MethodHandler_nativeGroth16ImportProvingKey(
    JNIEnv* env, jobject /* this */, jstring keyData) {
    // TODO: Implement key import
    return jni_utils::stringToJstring(env, "imported_key_id");
}

// ============================================================================
// PLONK JNI Functions
// ============================================================================

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_PlonkMethodHandler_nativePlonkUniversalSetup(
    JNIEnv* env, jobject /* this */, jint maxConstraints) {
    
    auto setup = acondevicehomoinfer::plonk::universalSetup(maxConstraints);
    return jni_utils::stringToJstring(env, setup.id);
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_PlonkMethodHandler_nativePlonkCompileCircuit(
    JNIEnv* env, jobject /* this */, jstring setupId, jstring circuitPath) {
    
    // TODO: Retrieve setup from storage
    acondevicehomoinfer::plonk::UniversalSetup setup;
    setup.id = jni_utils::jstringToString(env, setupId);
    
    std::string path = jni_utils::jstringToString(env, circuitPath);
    auto circuit = acondevicehomoinfer::plonk::compileCircuit(setup, path);
    
    return jni_utils::stringToJstring(env, circuit.id);
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_PlonkMethodHandler_nativePlonkProve(
    JNIEnv* env, jobject /* this */,
    jstring setupId, jstring circuitId,
    jobjectArray publicInputs, jobjectArray privateInputs) {
    
    // TODO: Retrieve setup and circuit from storage
    acondevicehomoinfer::plonk::UniversalSetup setup;
    setup.id = jni_utils::jstringToString(env, setupId);
    
    acondevicehomoinfer::plonk::Circuit circuit;
    circuit.id = jni_utils::jstringToString(env, circuitId);
    
    auto pubInputs = jni_utils::jstringArrayToVector(env, publicInputs);
    auto privInputs = jni_utils::jstringArrayToVector(env, privateInputs);
    
    auto proof = acondevicehomoinfer::plonk::prove(setup, circuit, pubInputs, privInputs);
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", proof.id);
    jni_utils::putStringInMap(env, result, "protocol", proof.protocol);
    jni_utils::putLongInMap(env, result, "timestamp", proof.timestamp);
    jni_utils::putIntInMap(env, result, "sizeBytes", proof.sizeBytes);
    
    return result;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_activecircuitry_acondevicehomoinfer_PlonkMethodHandler_nativePlonkVerify(
    JNIEnv* env, jobject /* this */,
    jstring verificationKeyId, jobject proofMap, jobjectArray publicInputs) {
    
    // TODO: Implement PLONK verification
    return JNI_TRUE;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_PlonkMethodHandler_nativePlonkCreateCustomGate(
    JNIEnv* env, jobject /* this */, jstring gateType, jobject parameters) {
    
    // TODO: Implement custom gate creation
    return jni_utils::stringToJstring(env, "custom_gate_id");
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_PlonkMethodHandler_nativePlonkAddLookupTable(
    JNIEnv* env, jobject /* this */, jobject tableData) {
    
    // TODO: Implement lookup table addition
    return jni_utils::stringToJstring(env, "lookup_table_id");
}

// ============================================================================
// Homomorphic Encryption JNI Functions
// ============================================================================

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeGenerateKeys(
    JNIEnv* env, jobject /* this */,
    jstring scheme, jint securityLevel, jint polyModulusDegree) {
    
    std::string schemeStr = jni_utils::jstringToString(env, scheme);
    acondevicehomoinfer::homomorphic::EncryptionScheme encScheme =
        acondevicehomoinfer::homomorphic::EncryptionScheme::CKKS;
    
    auto keys = acondevicehomoinfer::homomorphic::generateKeys(
        encScheme, securityLevel, polyModulusDegree);
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "publicKey", keys.publicKeyId);
    jni_utils::putStringInMap(env, result, "secretKey", keys.secretKeyId);
    jni_utils::putStringInMap(env, result, "relinKey", keys.relinKeyId);
    jni_utils::putStringInMap(env, result, "galoisKey", keys.galoisKeyId);
    
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeEncrypt(
    JNIEnv* env, jobject /* this */,
    jstring publicKey, jdoubleArray data, jintArray shape) {
    
    std::string pkId = jni_utils::jstringToString(env, publicKey);
    auto dataVec = jni_utils::jdoubleArrayToVector(env, data);
    auto shapeVec = jni_utils::jintArrayToVector(env, shape);
    
    auto encrypted = acondevicehomoinfer::homomorphic::encrypt(pkId, dataVec, shapeVec);
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", encrypted.id);
    jni_utils::putStringInMap(env, result, "ciphertext", 
        std::string(encrypted.ciphertext.begin(), encrypted.ciphertext.end()));
    jni_utils::putStringInMap(env, result, "scheme", "ckks");
    jni_utils::putIntInMap(env, result, "noiseBudget", encrypted.noiseBudget);
    jni_utils::putLongInMap(env, result, "timestamp", encrypted.timestamp);
    
    return result;
}

extern "C" JNIEXPORT jdoubleArray JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeDecrypt(
    JNIEnv* env, jobject /* this */,
    jstring secretKey, jobject encryptedData) {
    
    // TODO: Parse encrypted tensor from map and decrypt
    std::vector<double> decrypted = {0.1, 0.2, 0.3, 0.4, 0.5}; // Placeholder
    
    jdoubleArray result = env->NewDoubleArray(decrypted.size());
    env->SetDoubleArrayRegion(result, 0, decrypted.size(), decrypted.data());
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeAdd(
    JNIEnv* env, jobject /* this */, jobject tensor1, jobject tensor2) {
    
    // TODO: Parse tensors and perform addition
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "added_tensor_id");
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeMultiply(
    JNIEnv* env, jobject /* this */, jobject tensor1, jobject tensor2, jstring relinKey) {
    
    // TODO: Parse tensors and perform multiplication
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "multiplied_tensor_id");
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeMultiplyPlain(
    JNIEnv* env, jobject /* this */, jobject tensor, jdouble scalar) {
    
    // TODO: Implement plain multiplication
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "plain_mult_tensor_id");
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeRotate(
    JNIEnv* env, jobject /* this */, jobject tensor, jint steps, jstring galoisKey) {
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "rotated_tensor_id");
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeRelinearize(
    JNIEnv* env, jobject /* this */, jobject tensor, jstring relinKey) {
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "relinearized_tensor_id");
    return result;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeExportPublicKey(
    JNIEnv* env, jobject /* this */, jstring keyId) {
    return jni_utils::stringToJstring(env, "exported_public_key");
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_HomomorphicMethodHandler_nativeImportPublicKey(
    JNIEnv* env, jobject /* this */, jstring keyData) {
    return jni_utils::stringToJstring(env, "imported_public_key_id");
}

// ============================================================================
// Inference JNI Functions
// ============================================================================

extern "C" JNIEXPORT jstring JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeLoadModel(
    JNIEnv* env, jobject /* this */, jstring modelPath, jstring scheme) {
    
    std::string path = jni_utils::jstringToString(env, modelPath);
    auto model = acondevicehomoinfer::inference::loadModel(
        path, acondevicehomoinfer::homomorphic::EncryptionScheme::CKKS);
    
    return jni_utils::stringToJstring(env, model.id);
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeInfer(
    JNIEnv* env, jobject /* this */,
    jstring modelId, jobject input, jstring publicKey, jstring relinKey) {
    
    // TODO: Parse input tensor and perform inference
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "inference_output_tensor_id");
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeInferBatch(
    JNIEnv* env, jobject /* this */,
    jstring modelId, jobject inputs, jstring publicKey, jstring relinKey) {
    
    // TODO: Implement batch inference
    return env->NewObject(env->FindClass("java/util/ArrayList"),
        env->GetMethodID(env->FindClass("java/util/ArrayList"), "<init>", "()V"));
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeConv2d(
    JNIEnv* env, jobject /* this */,
    jobject input, jdoubleArray kernelWeights, jdoubleArray bias,
    jint stride, jstring padding) {
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "conv2d_output_id");
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeDense(
    JNIEnv* env, jobject /* this */,
    jobject input, jdoubleArray weights, jdoubleArray bias) {
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "dense_output_id");
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeActivation(
    JNIEnv* env, jobject /* this */,
    jobject input, jstring activationType, jdoubleArray coefficients) {
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "activation_output_id");
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeAveragePooling(
    JNIEnv* env, jobject /* this */,
    jobject input, jint poolSize, jint stride) {
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "id", "pooling_output_id");
    return result;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeGetModelInfo(
    JNIEnv* env, jobject /* this */, jstring modelId) {
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putStringInMap(env, result, "name", "Example Model");
    jni_utils::putStringInMap(env, result, "type", "CNN");
    return result;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeUnloadModel(
    JNIEnv* env, jobject /* this */, jstring modelId) {
    return JNI_TRUE;
}

extern "C" JNIEXPORT jobject JNICALL
Java_com_activecircuitry_acondevicehomoinfer_InferenceMethodHandler_nativeGetPerformanceMetrics(
    JNIEnv* env, jobject /* this */) {
    
    jobject result = jni_utils::createHashMap(env);
    jni_utils::putIntInMap(env, result, "lastInferenceTimeMs", 150);
    jni_utils::putIntInMap(env, result, "totalInferences", 42);
    return result;
}

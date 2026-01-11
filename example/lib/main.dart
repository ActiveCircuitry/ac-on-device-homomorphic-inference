import 'package:flutter/material.dart';
import 'package:acondevicehomoinfer/acondevicehomoinfer.dart';
import 'dart:async';

void main() {
  runApp(const MyApp());
}

class MyApp extends StatefulWidget {
  const MyApp({super.key});

  @override
  State<MyApp> createState() => _MyAppState();
}

class _MyAppState extends State<MyApp> {
  String _version = 'Unknown';
  bool _isSupported = false;
  bool _isInitialized = false;
  String _status = 'Not initialized';

  @override
  void initState() {
    super.initState();
    _initializeLibrary();
  }

  Future<void> _initializeLibrary() async {
    try {
      final platform = AcondevicehomoinferPlatform.instance;
      
      // Initialize library
      bool initialized = await platform.initialize();
      
      // Get version
      String version = await platform.getVersion();
      
      // Check device support
      bool supported = await platform.isDeviceSupported();
      
      setState(() {
        _isInitialized = initialized;
        _version = version;
        _isSupported = supported;
        _status = initialized ? 'Ready' : 'Initialization failed';
      });
    } catch (e) {
      setState(() {
        _status = 'Error: $e';
      });
    }
  }

  Future<void> _testGroth16() async {
    setState(() => _status = 'Testing Groth16...');
    
    try {
      // Setup
      final keys = await Groth16.setup('/path/to/circuit.r1cs');
      
      // Prove
      final proof = await Groth16.prove(
        provingKey: keys['provingKey']!,
        publicInputs: ['1', '2'],
        privateInputs: ['3', '4'],
      );
      
      // Verify
      final isValid = await Groth16.verify(
        verificationKey: keys['verificationKey']!,
        proof: proof,
        publicInputs: ['1', '2'],
      );
      
      setState(() {
        _status = 'Groth16: Proof ${isValid ? 'VALID' : 'INVALID'}';
      });
    } catch (e) {
      setState(() => _status = 'Groth16 Error: $e');
    }
  }

  Future<void> _testPLONK() async {
    setState(() => _status = 'Testing PLONK...');
    
    try {
      // Universal setup
      final setupId = await PLONK.universalSetup(1000);
      
      // Compile circuit
      final circuitId = await PLONK.compileCircuit(
        setupId: setupId,
        circuitPath: '/path/to/circuit',
      );
      
      // Prove
      final proof = await PLONK.prove(
        setupId: setupId,
        circuitId: circuitId,
        publicInputs: ['1', '2'],
        privateInputs: ['3', '4'],
      );
      
      setState(() {
        _status = 'PLONK: Proof generated (${proof.sizeBytes} bytes)';
      });
    } catch (e) {
      setState(() => _status = 'PLONK Error: $e');
    }
  }

  Future<void> _testHomomorphicEncryption() async {
    setState(() => _status = 'Testing Homomorphic Encryption...');
    
    try {
      // Generate keys
      final keys = await HomomorphicEncryption.generateKeys(
        scheme: EncryptionScheme.ckks,
        securityLevel: 128,
      );
      
      // Encrypt data
      final tensor1 = await HomomorphicEncryption.encrypt(
        publicKey: keys['publicKey']!,
        data: [1.0, 2.0, 3.0, 4.0],
        shape: [2, 2],
      );
      
      final tensor2 = await HomomorphicEncryption.encrypt(
        publicKey: keys['publicKey']!,
        data: [5.0, 6.0, 7.0, 8.0],
        shape: [2, 2],
      );
      
      // Homomorphic addition
      final sum = await HomomorphicEncryption.add(
        tensor1: tensor1,
        tensor2: tensor2,
      );
      
      // Decrypt result
      final decrypted = await HomomorphicEncryption.decrypt(
        secretKey: keys['secretKey']!,
        encryptedTensor: sum,
      );
      
      setState(() {
        _status = 'Homomorphic Addition: [${decrypted.take(4).join(", ")}]';
      });
    } catch (e) {
      setState(() => _status = 'Homomorphic Error: $e');
    }
  }

  Future<void> _testInference() async {
    setState(() => _status = 'Testing Homomorphic Inference...');
    
    try {
      // Generate keys
      final keys = await HomomorphicEncryption.generateKeys(
        scheme: EncryptionScheme.ckks,
      );
      
      // Load model
      final modelId = await HomomorphicInference.loadModel(
        modelPath: '/path/to/model.tflite',
        scheme: EncryptionScheme.ckks,
      );
      
      // Encrypt input
      final input = await HomomorphicEncryption.encrypt(
        publicKey: keys['publicKey']!,
        data: List.generate(784, (i) => i / 784.0), // Example: MNIST input
        shape: [1, 28, 28, 1],
      );
      
      // Perform inference
      final output = await HomomorphicInference.infer(
        modelId: modelId,
        input: input,
        publicKey: keys['publicKey']!,
        relinKey: keys['relinKey'],
      );
      
      // Decrypt output
      final result = await HomomorphicEncryption.decrypt(
        secretKey: keys['secretKey']!,
        encryptedTensor: output,
      );
      
      setState(() {
        _status = 'Inference: Output shape ${output.shape}, '
            'first values: [${result.take(3).join(", ")}]';
      });
    } catch (e) {
      setState(() => _status = 'Inference Error: $e');
    }
  }

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      home: Scaffold(
        appBar: AppBar(
          title: const Text('AconDeviceHomoInfer Example'),
          backgroundColor: Colors.blue,
        ),
        body: SingleChildScrollView(
          padding: const EdgeInsets.all(16.0),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.stretch,
            children: [
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16.0),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Text(
                        'Library Status',
                        style: Theme.of(context).textTheme.titleLarge,
                      ),
                      const SizedBox(height: 8),
                      Text('Version: $_version'),
                      Text('Initialized: ${_isInitialized ? "✓" : "✗"}'),
                      Text('Device Supported: ${_isSupported ? "✓" : "✗"}'),
                      const SizedBox(height: 8),
                      Container(
                        padding: const EdgeInsets.all(8),
                        decoration: BoxDecoration(
                          color: Colors.grey[200],
                          borderRadius: BorderRadius.circular(4),
                        ),
                        child: Text(
                          'Status: $_status',
                          style: const TextStyle(fontFamily: 'monospace'),
                        ),
                      ),
                    ],
                  ),
                ),
              ),
              const SizedBox(height: 16),
              Text(
                'Zero-Knowledge Proofs',
                style: Theme.of(context).textTheme.titleLarge,
              ),
              const SizedBox(height: 8),
              ElevatedButton.icon(
                onPressed: _isInitialized ? _testGroth16 : null,
                icon: const Icon(Icons.security),
                label: const Text('Test Groth16'),
              ),
              const SizedBox(height: 8),
              ElevatedButton.icon(
                onPressed: _isInitialized ? _testPLONK : null,
                icon: const Icon(Icons.lock),
                label: const Text('Test PLONK'),
              ),
              const SizedBox(height: 16),
              Text(
                'Homomorphic Encryption',
                style: Theme.of(context).textTheme.titleLarge,
              ),
              const SizedBox(height: 8),
              ElevatedButton.icon(
                onPressed: _isInitialized ? _testHomomorphicEncryption : null,
                icon: const Icon(Icons.calculate),
                label: const Text('Test Encryption & Operations'),
              ),
              const SizedBox(height: 16),
              Text(
                'Homomorphic Inference',
                style: Theme.of(context).textTheme.titleLarge,
              ),
              const SizedBox(height: 8),
              ElevatedButton.icon(
                onPressed: _isInitialized ? _testInference : null,
                icon: const Icon(Icons.psychology),
                label: const Text('Test ML Inference'),
              ),
              const SizedBox(height: 24),
              Card(
                color: Colors.blue[50],
                child: Padding(
                  padding: const EdgeInsets.all(16.0),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Text(
                        'About',
                        style: Theme.of(context).textTheme.titleMedium,
                      ),
                      const SizedBox(height: 8),
                      const Text(
                        'Active Circuitry On Device Homomorphic Inference Library\n\n'
                        'Developed by: Active Circuitry Private Ltd.\n'
                        'Author: Zeng Han Jun\n'
                        'Contact: activecircuitry@gmail.com\n\n'
                        'This library provides zero-knowledge proof generation '
                        '(Groth16, PLONK) and homomorphic inference capabilities '
                        'for privacy-preserving ML on Android devices.',
                        style: TextStyle(fontSize: 12),
                      ),
                    ],
                  ),
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }
}

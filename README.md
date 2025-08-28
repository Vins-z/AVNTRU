# Simple AVRNTRU: Simplified Post-Quantum Cryptosystem

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Build Status](https://img.shields.io/badge/build-passing-brightgreen)](#building-and-running)
[![Educational](https://img.shields.io/badge/purpose-educational-blue)](#educational-value)

This is a **simplified, standalone version** of the AVRNTRU post-quantum cryptosystem, designed for educational purposes and to demonstrate the core concepts without the complexity of the full implementation.

## Overview

The simplified implementation maintains the basic structure and functionality of NTRU while removing:
- Complex optimizations
- Product-form polynomials (simplified to basic sparse polynomials)  
- Advanced constant-time operations
- Sophisticated polynomial inversion algorithms
- Complex message encoding schemes

## What's Included

### Core Files
- `include/simple_avrntru.h` - Main header with simplified data structures
- `src/simple_avrntru.c` - High-level API implementation
- `src/simple_polynomial.c` - Basic polynomial arithmetic
- `src/simple_keygen.c` - Simplified key generation
- `src/simple_encrypt.c` - Basic encryption functionality
- `src/simple_decrypt.c` - Basic decryption functionality
- `src/simple_random.c` - Simple RNG implementation

### Examples and Build
- `examples/simple_test_example.c` - Test and demonstration program
- `Makefile.simple` - Build system for the simplified version

## Building and Running

```bash
# Build the simplified implementation
make all

# Run the test example
make test

# Create static library
make lib

# Clean build files
make clean

# Show help
make help
```

## Features

### ✅ Working Features
- **Key Generation**: Creates sparse polynomial private keys and public keys
- **Encryption**: Encrypts messages using the public key with random blinding
- **Decryption**: Decrypts ciphertext using the private key
- **Polynomial Arithmetic**: Basic operations on polynomials
- **Randomness**: Simple linear congruential generator
- **Multiple Encryptions**: Different ciphertexts for the same message

### ⚠️ Limitations  
- **Message Encoding**: Simplified encoding may not preserve message integrity
- **Security**: Not suitable for production use (simplified algorithms)
- **Polynomial Inversion**: Uses placeholder implementation
- **Parameter Set**: Only supports EES443EP1 (N=443, Q=2048, P=3, D=147)

## Usage Example

```c
#include "include/simple_avrntru.h"

int main() {
    // Initialize
    simple_ntru_init(0x12345678);
    
    // Generate keys
    key_pair_t keypair;
    simple_ntru_keygen(&keypair);
    
    // Encrypt
    ciphertext_t ciphertext;
    const char* message = "Hello, NTRU!";
    simple_ntru_encrypt(&ciphertext, (uint8_t*)message, 
                       strlen(message), &keypair.pub);
    
    // Decrypt
    uint8_t decrypted[64];
    uint16_t length;
    simple_ntru_decrypt(decrypted, &length, &ciphertext, &keypair.priv);
    
    // Cleanup
    simple_ntru_cleanup();
    return 0;
}
```

## System Parameters

- **N**: 443 (polynomial degree)
- **Q**: 2048 (modulus)  
- **P**: 3 (small modulus)
- **D**: 147 (weight parameter)

## Simplifications Made

1. **Data Structures**: 
   - Removed complex product-form polynomials
   - Simplified to basic sparse polynomial representation
   - Single parameter set only

2. **Algorithms**:
   - Basic polynomial multiplication instead of optimized convolution
   - Simplified key generation without proper inversion
   - Basic message encoding instead of sophisticated schemes

3. **Security**:
   - Simple LCG instead of cryptographically secure RNG
   - No constant-time guarantees
   - Removed side-channel resistance measures

4. **Optimizations**:
   - No AVR-specific optimizations
   - Standard C instead of assembly optimizations
   - No memory usage optimizations

## Educational Value

This simplified version is excellent for:
- Understanding NTRU concepts
- Learning about polynomial arithmetic
- Studying post-quantum cryptography basics
- Experimenting with cryptographic implementations
- Educational demonstrations

## Comparison with Full Implementation

| Feature | Full AVRNTRU | Simple AVRNTRU |
|---------|--------------|----------------|
| Lines of Code | ~3000+ | ~800 |
| Security | Production-ready | Educational only |
| Complexity | High | Low |
| Optimizations | Extensive | Basic |
| Parameter Sets | Multiple | Single |
| Memory Usage | Optimized | Standard |

## Future Improvements

To make this more functional, consider:
1. Implementing proper polynomial inversion
2. Adding better message encoding/decoding
3. Using cryptographically secure RNG
4. Adding more parameter sets
5. Implementing proper error handling

## License

This simplified implementation is provided for educational purposes. 
Refer to the main project license for usage terms.

## Disclaimer

**This simplified implementation is NOT secure and should NOT be used in production.** 
It's designed purely for educational and demonstration purposes to understand 
the basic concepts of NTRU post-quantum cryptography.
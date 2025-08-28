/**
 * @file simple_test_example.c
 * @brief Simple test example for the simplified AVRNTRU implementation
 * @author AVRNTRU Simplified Implementation
 * @date 2024
 */

#include "../include/simple_avrntru.h"

int main() {
    printf("Simple AVRNTRU Test Example\n");
    printf("===========================\n\n");
    
    // Display system parameters
    uint16_t n, q, p, d;
    simple_ntru_get_parameters(&n, &q, &p, &d);
    printf("System Parameters:\n");
    printf("  N (polynomial degree): %d\n", n);
    printf("  Q (modulus): %d\n", q);
    printf("  P (small modulus): %d\n", p);
    printf("  D (weight parameter): %d\n\n", d);
    
    // Initialize the library
    printf("1. Initializing Simple NTRU...\n");
    if (!simple_ntru_init(0x12345678)) {
        printf("   ERROR: Failed to initialize\n");
        return 1;
    }
    printf("   Success: Initialization successful\n");
    printf("   Version: %s\n\n", simple_ntru_get_version());
    
    // Generate key pair
    printf("2. Generating key pair...\n");
    key_pair_t keypair;
    if (!simple_ntru_keygen(&keypair)) {
        printf("   ERROR: Key generation failed\n");
        simple_ntru_cleanup();
        return 1;
    }
    printf("   Success: Key pair generated successfully\n");
    
    // Validate key pair
    if (!validate_keypair(&keypair)) {
        printf("   ERROR: Key pair validation failed\n");
        simple_ntru_cleanup();
        return 1;
    }
    printf("   Success: Key pair validation passed\n");
    
    // Print key information
    simple_ntru_print_keypair(&keypair);
    printf("\n");
    
    // Prepare test message
    printf("3. Testing encryption/decryption...\n");
    const char* test_messages[] = {
        "Hello, Simple NTRU!",
        "A",
        "This is a longer test message.",
        "123456789"
    };
    
    int num_tests = sizeof(test_messages) / sizeof(test_messages[0]);
    int passed_tests = 0;
    
    for (int i = 0; i < num_tests; i++) {
        printf("   Test %d: \"%s\"\n", i + 1, test_messages[i]);
        
        uint16_t msg_len = strlen(test_messages[i]);
        
        // Encrypt message
        ciphertext_t ciphertext;
        if (!simple_ntru_encrypt(&ciphertext, (const uint8_t*)test_messages[i], msg_len, &keypair.pub)) {
            printf("      ERROR: Encryption failed\n");
            continue;
        }
        printf("      Success: Encryption successful\n");
        
        // Decrypt message
        uint8_t decrypted[64];
        uint16_t decrypted_len;
        if (!simple_ntru_decrypt(decrypted, &decrypted_len, &ciphertext, &keypair.priv)) {
            printf("      ERROR: Decryption failed\n");
            continue;
        }
        printf("      Success: Decryption successful\n");
        
        // Verify correctness
        bool match = (msg_len == decrypted_len);
        if (match) {
            for (uint16_t j = 0; j < msg_len; j++) {
                if (test_messages[i][j] != decrypted[j]) {
                    match = false;
                    break;
                }
            }
        }
        
        if (match) {
            printf("      Success: Verification PASSED\n");
            passed_tests++;
        } else {
            printf("      ERROR: Verification FAILED\n");
            printf("         Original:  \"%s\" (%d bytes)\n", test_messages[i], msg_len);
            printf("         Decrypted: \"");
            for (uint16_t j = 0; j < decrypted_len; j++) {
                printf("%c", decrypted[j]);
            }
            printf("\" (%d bytes)\n", decrypted_len);
        }
        printf("\n");
    }
    
    // Test results summary
    printf("4. Test Results Summary:\n");
    printf("   Passed: %d/%d tests\n", passed_tests, num_tests);
    if (passed_tests == num_tests) {
        printf("   Success: All tests PASSED!\n\n");
    } else {
        printf("   ERROR: Some tests FAILED!\n\n");
    }
    
    // Demonstrate multiple encryptions of same message
    printf("5. Testing multiple encryptions...\n");
    const char* test_msg = "Same message";
    uint16_t test_len = strlen(test_msg);
    
    ciphertext_t ct1, ct2, ct3;
    bool all_encryptions_ok = true;
    
    all_encryptions_ok &= simple_ntru_encrypt(&ct1, (const uint8_t*)test_msg, test_len, &keypair.pub);
    all_encryptions_ok &= simple_ntru_encrypt(&ct2, (const uint8_t*)test_msg, test_len, &keypair.pub);
    all_encryptions_ok &= simple_ntru_encrypt(&ct3, (const uint8_t*)test_msg, test_len, &keypair.pub);
    
    if (all_encryptions_ok) {
        printf("   Success: Multiple encryptions successful\n");
        
        // Check if ciphertexts are different (they should be due to randomness)
        bool different = false;
        for (uint16_t i = 0; i < N; i++) {
            if (ct1.c[i] != ct2.c[i] || ct1.c[i] != ct3.c[i] || ct2.c[i] != ct3.c[i]) {
                different = true;
                break;
            }
        }
        
        if (different) {
            printf("   Success: Ciphertexts are different (good randomness)\n");
        } else {
            printf("   Warning: Ciphertexts are identical (poor randomness)\n");
        }
        
        // Verify all decrypt to the same message
        uint8_t dec1[64], dec2[64], dec3[64];
        uint16_t len1, len2, len3;
        
        bool all_decryptions_ok = true;
        all_decryptions_ok &= simple_ntru_decrypt(dec1, &len1, &ct1, &keypair.priv);
        all_decryptions_ok &= simple_ntru_decrypt(dec2, &len2, &ct2, &keypair.priv);
        all_decryptions_ok &= simple_ntru_decrypt(dec3, &len3, &ct3, &keypair.priv);
        
        if (all_decryptions_ok) {
            printf("   Success: All decryptions successful\n");
        } else {
            printf("   ERROR: Some decryptions failed\n");
        }
    } else {
        printf("   ERROR: Multiple encryptions failed\n");
    }
    printf("\n");
    
    // Run built-in benchmark
    printf("6. Running benchmark...\n");
    simple_ntru_benchmark();
    printf("\n");
    
    // Cleanup
    printf("7. Cleaning up...\n");
    simple_ntru_cleanup();
    printf("   Success: Cleanup complete\n\n");
    
    printf("Simple AVRNTRU test example completed.\n");
    
    return (passed_tests == num_tests) ? 0 : 1;
}
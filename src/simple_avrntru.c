/**
 * @file simple_avrntru.c
 * @brief Main implementation file for simplified AVRNTRU
 * @author AVRNTRU Simplified Implementation
 * @date 2024
 */

#include "../include/simple_avrntru.h"

// ============================================================================
// GLOBAL STATE
// ============================================================================

static simple_rng_t global_rng;
static bool is_initialized = false;

// ============================================================================
// HIGH-LEVEL API IMPLEMENTATION
// ============================================================================

bool simple_ntru_init(uint32_t seed) {
    rng_init(&global_rng, seed);
    is_initialized = true;
    return true;
}

bool simple_ntru_keygen(key_pair_t *keypair) {
    if (!is_initialized || !keypair) {
        return false;
    }
    
    return keygen(keypair, &global_rng);
}

bool simple_ntru_encrypt(ciphertext_t *ciphertext, const uint8_t *data, 
                         uint16_t length, const public_key_t *pubkey) {
    
    if (!is_initialized || !ciphertext || !data || !pubkey || length == 0) {
        return false;
    }
    
    // Prepare message structure
    message_t message;
    message.length = (length < sizeof(message.data)) ? length : sizeof(message.data);
    
    for (uint16_t i = 0; i < message.length; i++) {
        message.data[i] = data[i];
    }
    
    return encrypt(ciphertext, &message, pubkey, &global_rng);
}

bool simple_ntru_decrypt(uint8_t *data, uint16_t *length, 
                         const ciphertext_t *ciphertext, const private_key_t *privkey) {
    
    if (!is_initialized || !data || !length || !ciphertext || !privkey) {
        return false;
    }
    
    message_t message;
    if (!decrypt(&message, ciphertext, privkey)) {
        return false;
    }
    
    // Copy decrypted data
    *length = message.length;
    for (uint16_t i = 0; i < message.length; i++) {
        data[i] = message.data[i];
    }
    
    return true;
}

void simple_ntru_cleanup(void) {
    if (is_initialized) {
        secure_clear(&global_rng, sizeof(global_rng));
        is_initialized = false;
    }
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

bool simple_ntru_is_initialized(void) {
    return is_initialized;
}

const char* simple_ntru_get_version(void) {
    return "Simple AVRNTRU v1.0";
}

void simple_ntru_get_parameters(uint16_t *n, uint16_t *q, uint16_t *p, uint16_t *d) {
    if (n) *n = N;
    if (q) *q = Q;
    if (p) *p = P;
    if (d) *d = D;
}

// ============================================================================
// DEMONSTRATION FUNCTIONS
// ============================================================================

void simple_ntru_print_keypair(const key_pair_t *keypair) {
    if (!keypair) {
        return;
    }
    
    printf("Key Pair Information:\n");
    printf("  Private key f: %d positive, %d negative coefficients\n",
           keypair->priv.f.pos_count, keypair->priv.f.neg_count);
    
    printf("  Public key h: ");
    for (uint16_t i = 0; i < 10; i++) { // Print first 10 coefficients
        printf("%d ", keypair->pub.h[i]);
    }
    printf("... (showing first 10 of %d coefficients)\n", N);
}

void simple_ntru_print_sparse_poly(const sparse_poly_t *poly, const char *name) {
    if (!poly || !name) {
        return;
    }
    
    printf("%s: ", name);
    printf("pos=[");
    for (uint16_t i = 0; i < poly->pos_count; i++) {
        printf("%d", poly->pos_indices[i]);
        if (i < poly->pos_count - 1) printf(",");
    }
    printf("] neg=[");
    for (uint16_t i = 0; i < poly->neg_count; i++) {
        printf("%d", poly->neg_indices[i]);
        if (i < poly->neg_count - 1) printf(",");
    }
    printf("]\n");
}

// ============================================================================
// SIMPLE BENCHMARK FUNCTION
// ============================================================================

void simple_ntru_benchmark(void) {
    printf("Simple AVRNTRU Benchmark\n");
    printf("========================\n");
    
    if (!simple_ntru_init(0x12345678)) {
        printf("Failed to initialize\n");
        return;
    }
    
    // Key generation
    printf("Key generation... ");
    key_pair_t keypair;
    if (simple_ntru_keygen(&keypair)) {
        printf("OK\n");
    } else {
        printf("FAILED\n");
        return;
    }
    
    // Encryption
    printf("Encryption... ");
    uint8_t test_message[] = "Hello, Simple NTRU!";
    uint16_t msg_len = strlen((char*)test_message);
    
    ciphertext_t ciphertext;
    if (simple_ntru_encrypt(&ciphertext, test_message, msg_len, &keypair.pub)) {
        printf("OK\n");
    } else {
        printf("FAILED\n");
        return;
    }
    
    // Decryption
    printf("Decryption... ");
    uint8_t decrypted_message[64];
    uint16_t decrypted_len;
    
    if (simple_ntru_decrypt(decrypted_message, &decrypted_len, &ciphertext, &keypair.priv)) {
        printf("OK\n");
        printf("Original:  \"%s\" (%d bytes)\n", test_message, msg_len);
        printf("Decrypted: \"");
        for (uint16_t i = 0; i < decrypted_len; i++) {
            printf("%c", decrypted_message[i]);
        }
        printf("\" (%d bytes)\n", decrypted_len);
        
        // Verify
        if (msg_len == decrypted_len && 
            memcmp(test_message, decrypted_message, msg_len) == 0) {
            printf("Verification: PASSED\n");
        } else {
            printf("Verification: FAILED\n");
        }
    } else {
        printf("FAILED\n");
    }
    
    simple_ntru_cleanup();
    printf("Benchmark complete.\n");
}
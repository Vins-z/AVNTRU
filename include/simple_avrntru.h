/**
 * @file simple_avrntru.h
 * @brief Simplified AVRNTRU: Basic Post-Quantum Cryptosystem
 * @author AVRNTRU Simplified Implementation
 * @date 2024
 * 
 * This is a simplified version of AVRNTRU that maintains core functionality
 * while removing complex optimizations and features for better readability.
 */

#ifndef SIMPLE_AVRNTRU_H
#define SIMPLE_AVRNTRU_H

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

// ============================================================================
// SIMPLIFIED PARAMETERS (EES443EP1 ONLY)
// ============================================================================

#define N 443             // Polynomial degree
#define Q 2048            // Modulus (2^11)
#define P 3               // Small modulus
#define D 147             // Weight parameter (~N/3)

// ============================================================================
// SIMPLIFIED DATA STRUCTURES
// ============================================================================

/**
 * @brief Polynomial coefficient type
 */
typedef uint16_t coeff_t;

/**
 * @brief Dense polynomial representation
 */
typedef coeff_t polynomial_t[N];

/**
 * @brief Sparse ternary polynomial (indices only)
 */
typedef struct {
    uint16_t pos_indices[D];  // Indices of +1 coefficients
    uint16_t neg_indices[D];  // Indices of -1 coefficients
    uint16_t pos_count;       // Number of +1 coefficients
    uint16_t neg_count;       // Number of -1 coefficients
} sparse_poly_t;

/**
 * @brief Public key structure
 */
typedef struct {
    polynomial_t h;           // Public key polynomial
} public_key_t;

/**
 * @brief Private key structure
 */
typedef struct {
    sparse_poly_t f;          // Private key polynomial (sparse)
    sparse_poly_t f_inv;      // Inverse of private key (sparse, if available)
} private_key_t;

/**
 * @brief Key pair structure
 */
typedef struct {
    public_key_t pub;
    private_key_t priv;
} key_pair_t;

/**
 * @brief Message structure
 */
typedef struct {
    uint8_t data[N/8 + 1];    // Message data
    uint16_t length;          // Message length in bytes
} message_t;

/**
 * @brief Ciphertext structure
 */
typedef struct {
    polynomial_t c;           // Ciphertext polynomial
} ciphertext_t;

/**
 * @brief Simple RNG state
 */
typedef struct {
    uint32_t state;           // Simple RNG state
} simple_rng_t;

// ============================================================================
// BASIC UTILITY FUNCTIONS
// ============================================================================

/**
 * @brief Modular reduction
 */
static inline uint16_t mod_q(uint32_t x) {
    return (uint16_t)(x % Q);
}

/**
 * @brief Center lift coefficient
 */
static inline int16_t center_lift(uint16_t x) {
    return (x > Q/2) ? (int16_t)x - Q : (int16_t)x;
}

// ============================================================================
// POLYNOMIAL OPERATIONS
// ============================================================================

/**
 * @brief Set polynomial to zero
 */
void poly_zero(polynomial_t poly);

/**
 * @brief Copy polynomial
 */
void poly_copy(polynomial_t dest, const polynomial_t src);

/**
 * @brief Add two polynomials modulo q
 */
void poly_add(polynomial_t result, const polynomial_t a, const polynomial_t b);

/**
 * @brief Subtract two polynomials modulo q
 */
void poly_sub(polynomial_t result, const polynomial_t a, const polynomial_t b);

/**
 * @brief Multiply polynomial by sparse polynomial
 */
void poly_sparse_mul(polynomial_t result, const polynomial_t dense, const sparse_poly_t *sparse);

/**
 * @brief Convert sparse polynomial to dense
 */
void sparse_to_dense(polynomial_t dense, const sparse_poly_t *sparse);

/**
 * @brief Reduce polynomial coefficients modulo p
 */
void poly_mod_p(polynomial_t poly);

// ============================================================================
// SPARSE POLYNOMIAL OPERATIONS
// ============================================================================

/**
 * @brief Initialize sparse polynomial to zero
 */
void sparse_zero(sparse_poly_t *poly);

/**
 * @brief Generate random sparse ternary polynomial
 */
bool sparse_random(sparse_poly_t *poly, uint16_t ones, uint16_t minus_ones, simple_rng_t *rng);

// ============================================================================
// RANDOM NUMBER GENERATOR
// ============================================================================

/**
 * @brief Initialize simple RNG
 */
void rng_init(simple_rng_t *rng, uint32_t seed);

/**
 * @brief Generate random 32-bit value
 */
uint32_t rng_next(simple_rng_t *rng);

/**
 * @brief Generate random value in range [0, max)
 */
uint16_t rng_range(simple_rng_t *rng, uint16_t max);

// ============================================================================
// KEY GENERATION
// ============================================================================

/**
 * @brief Generate key pair
 */
bool keygen(key_pair_t *keypair, simple_rng_t *rng);

/**
 * @brief Simple polynomial inversion (for small polynomials)
 */
bool poly_invert(sparse_poly_t *inv, const sparse_poly_t *poly, simple_rng_t *rng);

/**
 * @brief Compute public key from private key components
 */
bool compute_public_key(public_key_t *pubkey, const sparse_poly_t *f, 
                       const sparse_poly_t *g, simple_rng_t *rng);

// ============================================================================
// ENCRYPTION/DECRYPTION
// ============================================================================

/**
 * @brief Encrypt message
 */
bool encrypt(ciphertext_t *ciphertext, const message_t *message, 
             const public_key_t *pubkey, simple_rng_t *rng);

/**
 * @brief Decrypt ciphertext
 */
bool decrypt(message_t *message, const ciphertext_t *ciphertext, 
             const private_key_t *privkey);

// ============================================================================
// MESSAGE ENCODING/DECODING
// ============================================================================

/**
 * @brief Encode message to sparse polynomial
 */
void encode_message(sparse_poly_t *poly, const message_t *message);

/**
 * @brief Decode sparse polynomial to message
 */
bool decode_message(message_t *message, const sparse_poly_t *poly);

// ============================================================================
// HIGH-LEVEL API
// ============================================================================

/**
 * @brief Initialize the library
 */
bool simple_ntru_init(uint32_t seed);

/**
 * @brief Generate key pair (high-level)
 */
bool simple_ntru_keygen(key_pair_t *keypair);

/**
 * @brief Encrypt message (high-level)
 */
bool simple_ntru_encrypt(ciphertext_t *ciphertext, const uint8_t *data, 
                         uint16_t length, const public_key_t *pubkey);

/**
 * @brief Decrypt message (high-level)
 */
bool simple_ntru_decrypt(uint8_t *data, uint16_t *length, 
                         const ciphertext_t *ciphertext, const private_key_t *privkey);

/**
 * @brief Cleanup library
 */
void simple_ntru_cleanup(void);

/**
 * @brief Secure memory clearing
 */
void secure_clear(void *ptr, size_t size);

// ============================================================================
// UTILITY AND DEMONSTRATION FUNCTIONS
// ============================================================================

/**
 * @brief Check if library is initialized
 */
bool simple_ntru_is_initialized(void);

/**
 * @brief Get version string
 */
const char* simple_ntru_get_version(void);

/**
 * @brief Get system parameters
 */
void simple_ntru_get_parameters(uint16_t *n, uint16_t *q, uint16_t *p, uint16_t *d);

/**
 * @brief Print key pair information (for debugging)
 */
void simple_ntru_print_keypair(const key_pair_t *keypair);

/**
 * @brief Print sparse polynomial (for debugging)
 */
void simple_ntru_print_sparse_poly(const sparse_poly_t *poly, const char *name);

/**
 * @brief Run simple benchmark
 */
void simple_ntru_benchmark(void);

// ============================================================================
// VALIDATION
// ============================================================================

/**
 * @brief Validate key pair
 */
bool validate_keypair(const key_pair_t *keypair);

/**
 * @brief Validate sparse polynomial
 */
bool validate_sparse_poly(const sparse_poly_t *poly);

#ifdef __cplusplus
}
#endif

#endif // SIMPLE_AVRNTRU_H
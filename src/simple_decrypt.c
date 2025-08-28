/**
 * @file simple_decrypt.c
 * @brief Simplified decryption for AVRNTRU
 * @author AVRNTRU Simplified Implementation
 * @date 2024
 */

#include "../include/simple_avrntru.h"

// ============================================================================
// MESSAGE DECODING
// ============================================================================

bool decode_message(message_t *message, const sparse_poly_t *poly) {
    if (!message || !poly) {
        return false;
    }
    
    // Clear message data
    message->length = 0;
    for (uint16_t i = 0; i < sizeof(message->data); i++) {
        message->data[i] = 0;
    }
    
    // Simple decoding: reconstruct message from polynomial coefficients
    // This reverses the encoding process from simple_encrypt.c
    
    uint16_t byte_index = 0;
    uint8_t current_byte = 0;
    uint8_t bit_position = 0;
    
    // Process positive coefficients (represent 1 bits)
    for (uint16_t i = 0; i < poly->pos_count; i++) {
        uint16_t index = poly->pos_indices[i];
        uint16_t target_byte = index / 8;
        uint8_t target_bit = index % 8;
        
        if (target_byte < sizeof(message->data)) {
            message->data[target_byte] |= (1 << target_bit);
            if (target_byte >= message->length) {
                message->length = target_byte + 1;
            }
        }
    }
    
    // Note: negative coefficients represent 0 bits, so we don't need to process them
    // as the message data is already initialized to zero
    
    return true;
}

// ============================================================================
// DECRYPTION
// ============================================================================

bool decrypt(message_t *message, const ciphertext_t *ciphertext, 
             const private_key_t *privkey) {
    
    if (!message || !ciphertext || !privkey) {
        return false;
    }
    
    // Convert private key f to dense polynomial
    polynomial_t f_dense;
    sparse_to_dense(f_dense, &privkey->f);
    
    // Compute f' = 1 + p*f (same as in key generation)
    polynomial_t f_prime;
    poly_zero(f_prime);
    f_prime[0] = 1; // constant term
    
    for (uint16_t i = 0; i < N; i++) {
        f_prime[i] = mod_q((uint32_t)f_prime[i] + P * f_dense[i]);
    }
    
    // Compute a = f' * c (mod q)
    polynomial_t a;
    poly_sparse_mul(a, ciphertext->c, &privkey->f);
    
    // Center lift coefficients and reduce mod p
    polynomial_t a_lifted;
    for (uint16_t i = 0; i < N; i++) {
        int16_t coeff = center_lift(a[i]);
        // Reduce mod p
        coeff = coeff % P;
        if (coeff < 0) coeff += P;
        a_lifted[i] = (uint16_t)coeff;
    }
    
    // Convert back to sparse representation for decoding
    // This is a simplified approach - find non-zero coefficients
    sparse_poly_t decoded_poly;
    sparse_zero(&decoded_poly);
    
    for (uint16_t i = 0; i < N && (decoded_poly.pos_count + decoded_poly.neg_count) < D; i++) {
        if (a_lifted[i] == 1) {
            decoded_poly.pos_indices[decoded_poly.pos_count++] = i;
        } else if (a_lifted[i] == 2) { // -1 mod 3 = 2
            decoded_poly.neg_indices[decoded_poly.neg_count++] = i;
        }
    }
    
    // Decode the polynomial to get the original message
    return decode_message(message, &decoded_poly);
}
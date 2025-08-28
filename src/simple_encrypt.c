/**
 * @file simple_encrypt.c
 * @brief Simplified encryption for AVRNTRU
 * @author AVRNTRU Simplified Implementation
 * @date 2024
 */

#include "../include/simple_avrntru.h"

// ============================================================================
// MESSAGE ENCODING
// ============================================================================

void encode_message(sparse_poly_t *poly, const message_t *message) {
    sparse_zero(poly);
    
    // Simple encoding: map message bytes to polynomial coefficients
    // This is a very simplified encoding scheme
    
    uint16_t pos_count = 0;
    uint16_t neg_count = 0;
    
    for (uint16_t i = 0; i < message->length && (pos_count + neg_count) < D; i++) {
        uint8_t byte = message->data[i];
        
        // Use each bit of the byte to determine coefficient placement
        for (uint8_t bit = 0; bit < 8 && (pos_count + neg_count) < D; bit++) {
            uint16_t index = (i * 8 + bit) % N;
            
            if (byte & (1 << bit)) {
                // Bit is 1, add positive coefficient
                if (pos_count < D) {
                    poly->pos_indices[pos_count++] = index;
                    poly->pos_count = pos_count;
                }
            } else {
                // Bit is 0, add negative coefficient (for distinction)
                if (neg_count < D) {
                    poly->neg_indices[neg_count++] = index;
                    poly->neg_count = neg_count;
                }
            }
        }
    }
}

// ============================================================================
// ENCRYPTION
// ============================================================================

bool encrypt(ciphertext_t *ciphertext, const message_t *message, 
             const public_key_t *pubkey, simple_rng_t *rng) {
    
    if (!ciphertext || !message || !pubkey || !rng) {
        return false;
    }
    
    // Encode message to sparse polynomial
    sparse_poly_t m_poly;
    encode_message(&m_poly, message);
    
    // Generate random blinding polynomial r
    sparse_poly_t r;
    uint16_t r_ones = D / 3;
    uint16_t r_minus_ones = D / 3;
    
    if (!sparse_random(&r, r_ones, r_minus_ones, rng)) {
        return false;
    }
    
    // Convert message polynomial to dense
    polynomial_t m_dense;
    sparse_to_dense(m_dense, &m_poly);
    
    // Compute r * h
    polynomial_t rh;
    poly_sparse_mul(rh, pubkey->h, &r);
    
    // Compute ciphertext: c = r * h + m (mod q)
    poly_add(ciphertext->c, rh, m_dense);
    
    return true;
}
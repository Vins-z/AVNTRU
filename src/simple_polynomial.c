/**
 * @file simple_polynomial.c
 * @brief Simplified polynomial arithmetic for AVRNTRU
 * @author AVRNTRU Simplified Implementation
 * @date 2024
 */

#include "../include/simple_avrntru.h"

// ============================================================================
// BASIC POLYNOMIAL OPERATIONS
// ============================================================================

void poly_zero(polynomial_t poly) {
    for (uint16_t i = 0; i < N; i++) {
        poly[i] = 0;
    }
}

void poly_copy(polynomial_t dest, const polynomial_t src) {
    for (uint16_t i = 0; i < N; i++) {
        dest[i] = src[i];
    }
}

void poly_add(polynomial_t result, const polynomial_t a, const polynomial_t b) {
    for (uint16_t i = 0; i < N; i++) {
        result[i] = mod_q((uint32_t)a[i] + b[i]);
    }
}

void poly_sub(polynomial_t result, const polynomial_t a, const polynomial_t b) {
    for (uint16_t i = 0; i < N; i++) {
        result[i] = mod_q((uint32_t)a[i] + Q - b[i]);
    }
}

void poly_mod_p(polynomial_t poly) {
    for (uint16_t i = 0; i < N; i++) {
        int16_t coeff = center_lift(poly[i]);
        coeff = coeff % P;
        if (coeff < 0) coeff += P;
        poly[i] = (uint16_t)coeff;
    }
}

// ============================================================================
// SPARSE POLYNOMIAL OPERATIONS
// ============================================================================

void sparse_zero(sparse_poly_t *poly) {
    poly->pos_count = 0;
    poly->neg_count = 0;
}

void sparse_to_dense(polynomial_t dense, const sparse_poly_t *sparse) {
    poly_zero(dense);
    
    // Set +1 coefficients
    for (uint16_t i = 0; i < sparse->pos_count; i++) {
        dense[sparse->pos_indices[i]] = 1;
    }
    
    // Set -1 coefficients
    for (uint16_t i = 0; i < sparse->neg_count; i++) {
        dense[sparse->neg_indices[i]] = Q - 1; // -1 mod Q
    }
}

bool sparse_random(sparse_poly_t *poly, uint16_t ones, uint16_t minus_ones, simple_rng_t *rng) {
    if (ones + minus_ones > N) {
        return false;
    }
    
    sparse_zero(poly);
    
    // Generate indices for +1 coefficients
    for (uint16_t i = 0; i < ones; i++) {
        uint16_t idx;
        bool duplicate;
        
        // Find unique index
        do {
            idx = rng_range(rng, N);
            duplicate = false;
            
            // Check for duplicates in positive indices
            for (uint16_t j = 0; j < poly->pos_count; j++) {
                if (poly->pos_indices[j] == idx) {
                    duplicate = true;
                    break;
                }
            }
            
            // Check for duplicates in negative indices
            if (!duplicate) {
                for (uint16_t j = 0; j < poly->neg_count; j++) {
                    if (poly->neg_indices[j] == idx) {
                        duplicate = true;
                        break;
                    }
                }
            }
        } while (duplicate);
        
        poly->pos_indices[poly->pos_count++] = idx;
    }
    
    // Generate indices for -1 coefficients
    for (uint16_t i = 0; i < minus_ones; i++) {
        uint16_t idx;
        bool duplicate;
        
        // Find unique index
        do {
            idx = rng_range(rng, N);
            duplicate = false;
            
            // Check for duplicates in positive indices
            for (uint16_t j = 0; j < poly->pos_count; j++) {
                if (poly->pos_indices[j] == idx) {
                    duplicate = true;
                    break;
                }
            }
            
            // Check for duplicates in negative indices
            if (!duplicate) {
                for (uint16_t j = 0; j < poly->neg_count; j++) {
                    if (poly->neg_indices[j] == idx) {
                        duplicate = true;
                        break;
                    }
                }
            }
        } while (duplicate);
        
        poly->neg_indices[poly->neg_count++] = idx;
    }
    
    return true;
}

// ============================================================================
// SPARSE CONVOLUTION
// ============================================================================

void poly_sparse_mul(polynomial_t result, const polynomial_t dense, const sparse_poly_t *sparse) {
    poly_zero(result);
    
    // Add contributions for +1 coefficients
    for (uint16_t t = 0; t < sparse->pos_count; t++) {
        uint16_t shift = sparse->pos_indices[t];
        for (uint16_t i = 0; i < N; i++) {
            uint16_t k = (i + shift) % N;
            result[k] = mod_q((uint32_t)result[k] + dense[i]);
        }
    }
    
    // Subtract contributions for -1 coefficients
    for (uint16_t t = 0; t < sparse->neg_count; t++) {
        uint16_t shift = sparse->neg_indices[t];
        for (uint16_t i = 0; i < N; i++) {
            uint16_t k = (i + shift) % N;
            result[k] = mod_q((uint32_t)result[k] + Q - dense[i]);
        }
    }
}

// ============================================================================
// VALIDATION
// ============================================================================

bool validate_sparse_poly(const sparse_poly_t *poly) {
    if (!poly) {
        return false;
    }
    
    // Check bounds
    if (poly->pos_count > D || poly->neg_count > D) {
        return false;
    }
    
    // Check index validity and uniqueness
    for (uint16_t i = 0; i < poly->pos_count; i++) {
        if (poly->pos_indices[i] >= N) {
            return false;
        }
        
        // Check for duplicates in positive indices
        for (uint16_t j = i + 1; j < poly->pos_count; j++) {
            if (poly->pos_indices[i] == poly->pos_indices[j]) {
                return false;
            }
        }
        
        // Check for overlap with negative indices
        for (uint16_t j = 0; j < poly->neg_count; j++) {
            if (poly->pos_indices[i] == poly->neg_indices[j]) {
                return false;
            }
        }
    }
    
    for (uint16_t i = 0; i < poly->neg_count; i++) {
        if (poly->neg_indices[i] >= N) {
            return false;
        }
        
        // Check for duplicates in negative indices
        for (uint16_t j = i + 1; j < poly->neg_count; j++) {
            if (poly->neg_indices[i] == poly->neg_indices[j]) {
                return false;
            }
        }
    }
    
    return true;
}
/**
 * @file simple_random.c
 * @brief Simplified random number generator for AVRNTRU
 * @author AVRNTRU Simplified Implementation
 * @date 2024
 */

#include "../include/simple_avrntru.h"

// ============================================================================
// SIMPLE LINEAR CONGRUENTIAL GENERATOR (LCG)
// ============================================================================

void rng_init(simple_rng_t *rng, uint32_t seed) {
    if (seed == 0) {
        seed = 1; // Avoid zero seed
    }
    rng->state = seed;
}

uint32_t rng_next(simple_rng_t *rng) {
    // Simple LCG: state = (a * state + c) mod m
    // Using parameters from Numerical Recipes
    const uint32_t a = 1664525;
    const uint32_t c = 1013904223;
    
    rng->state = a * rng->state + c;
    return rng->state;
}

uint16_t rng_range(simple_rng_t *rng, uint16_t max) {
    if (max == 0) {
        return 0;
    }
    
    // Simple modulo method (not perfectly uniform but good enough for demo)
    return (uint16_t)(rng_next(rng) % max);
}

// ============================================================================
// SECURE MEMORY CLEARING (BASIC VERSION)
// ============================================================================

void secure_clear(void *ptr, size_t size) {
    if (ptr && size > 0) {
        volatile uint8_t *p = (volatile uint8_t *)ptr;
        for (size_t i = 0; i < size; i++) {
            p[i] = 0;
        }
    }
}
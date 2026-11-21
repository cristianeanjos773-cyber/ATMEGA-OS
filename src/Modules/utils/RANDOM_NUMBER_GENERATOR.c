#include <Modules/utils/RANDOM_NUMBER_GENERATOR.h> 

static uint32_t prng_state = 1;

uint32_t generate_hardware_seed(void) {
    uint32_t seed = 0;
    
    for (uint8_t i = 0; i < 32; i++) {
        // Shift the existing seed left to make room for the next bit
        seed <<= 1;
        // Take only the lowest, most volatile bit (noise) of the ADC read
        seed |= (ADC_READ(7) & 0x01);
    }
    
    // Xorshift fails if the state is exactly 0
    if (seed == 0) {
        seed = 0x55AA55AA; 
    }
    
    return seed;
}

/*
 * 4. Xorshift32 PRNG Algorithm
 * Extremely fast on 8-bit AVR compared to standard rand()
 */
uint32_t random_get_32(void) {
    uint32_t x = prng_state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    prng_state = x;
    return x;
}

/*
 * 5. Scale the number to your desired range [min, max]
 */
uint16_t random_get_range(uint16_t min, uint16_t max) {
    if (min >= max) return min;
    return min + (uint16_t)(random_get_32() % (max - min + 1));
}
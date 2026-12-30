#ifndef TEST_BITPACK_H
#define TEST_BITPACK_H
#include <stdint.h>


static inline void bit_set(uint8_t* reg, uint8_t mask) { // only turns on bits set as 1 in the mask.
    *reg |= mask;                                        // (doesn't overwrite 0 bits)
}
//clears only the bits set in mask, leaving the rest of *reg untouched.
// ~mask turns target bits to 0 and all other bits to 1, so AND-ing clears only targets.
static inline void bit_clear(uint8_t* reg, uint8_t mask) {
    *reg &= (uint8_t)(~mask);
}

static inline void bit_reset(uint8_t* reg) { // wipes and sets all bits to 0.
    *reg = 0;
}

static inline void bit_toggle(uint8_t* reg, uint8_t mask) { // toggles bits (XOR) set in the mask. (0 -> 1, 1 -> 0)
    *reg ^= mask;
}

static inline int bit_read(const uint8_t* reg, uint8_t mask) { // reads and returns 1 if any bit is ON, 0 otherwise.
    return (*reg & mask) !=0;
    }

static inline void bit_flip_all(uint8_t* reg) { // inverts all 8 bits inside the byte.
    *reg = (uint8_t)(~(*reg));
}
static inline int bit_count(const uint8_t* reg) { // counts how many bits are currently set to 1.
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (((*reg >> i) & 1) == 1) {
            count++;
        }

    }
    return count;
}
#endif //TEST_BITPACK_H
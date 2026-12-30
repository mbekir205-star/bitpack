#include <cassert>
#include <cstdint>
#include "bitpack.h"
#include <iostream>

int main() {
    constexpr uint8_t BIT_POWER = 1 << 0; // 0000 0001
    constexpr uint8_t BIT_TX    = 1 << 2; // 0000 0100

    // showing the functions in use below.

    uint8_t status = 0;

    bit_set(&status, BIT_POWER);
    bit_set(&status, BIT_TX);
    assert(status == 0b00000101);

    bit_clear(&status, BIT_TX);
    assert(status == 0b00000001);

    bit_toggle(&status, BIT_TX);
    assert(status == 0b00000101);

    bit_toggle(&status, BIT_TX);
    assert(status == 0b00000001);

    bit_reset(&status);
    assert(status == 0b00000000);

    bit_set(&status, BIT_POWER);
    assert(status == 0b00000001);

    bit_set(&status, BIT_TX);
    assert(status == 0b00000101);

    constexpr uint8_t BIT_ERR = 1 << 1; // 0000 0010 (stays off)

    assert(bit_read(&status, BIT_POWER) == 1);
    assert(bit_read(&status, BIT_ERR) == 0);

    int active = bit_count(&status);
    assert(active == 2);
    std::cout << active << '\n';

    bit_flip_all(&status);
    assert(status == 0b11111010);

    return 0;
}

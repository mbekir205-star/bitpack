# bitpack.h
![C/C++](https://img.shields.io/badge/language-C%2FC%2B%2B-blue?style=flat-square&logo=cplusplus)
![Dependencies](https://img.shields.io/badge/dependencies-none-brightgreen?style=flat-square)
![Header Only](https://img.shields.io/badge/header--only-yes-informational?style=flat-square)
![License](https://img.shields.io/badge/license-MIT-yellow?style=flat-square)
[![Tests](https://img.shields.io/badge/tests-assert-success?style=flat-square)](./test.cpp)



A C/C++ compatible header file that makes bitwise operations simpler.

## Architecture

- **`bitpack.h`** — This is the header file. It contains all the functions for bitwise operations. Functions use `static inline` + `<stdint.h>` for minimal overhead and to avoid linker collisions.
- **`test.cpp`** — This is the test file. It contains examples of how each function is called and used. ``assert()`` and ``printing`` live here because I wanted the user to have versatility in the way they use the header functions. Instead of hard coding ``printing`` or ``assert()``, I decided to let the user decide in their source file whether or not they want to include those dependencies. This ensures that the header stays depedency-free and can be used across all sorts of applications.

## Functions

### Modifiers (`uint8_t*`, returns `void`)
| Function | What it does |
| :--- | :--- |
| `bit_set(reg, mask)` | Sets bits marked as `1` in `mask`.|
| `bit_clear(reg, mask)` | Clears only the bits set in `mask`, leaving the rest of *reg untouched.|
| `bit_reset(reg)` | Wipes and sets all bits to `0`.|
| `bit_toggle(reg, mask)` | Toggles bits (XOR) set in the ``mask``. (`0` -> `1`, `1` -> `0`)|
| `bit_flip_all(reg)` | Inverts all `8` bits inside the byte.|

### Readers (`const uint8_t*`, returns `int`)
| Function | What it does |
| :--- | :--- |
| `bit_read(reg, mask)` | Reads and returns `1` if any bit in ``mask`` is ON, `0` otherwise.|
| `bit_count(reg)` | Counts how many bits are currently set to `1`.|

## Usage

```cpp
#include <cstdint.h>
#include "bitpack.h"
#include <iostream>
#include <cassert>

int main() {
    constexpr uint8_t BIT_POWER = 1 << 0; // 0000 0001
    constexpr uint8_t BIT_TX    = 1 << 2; // 0000 0100

    // showing the functions in use below.

    uint8_t status = 0;

    bit_set(&status, BIT_POWER);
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
```

## Build & Run Tests

```bash
g++ -Wall -Wextra test.cpp -o test
./test
```

#pragma once
#include <cstdint>
#include <cstddef>
#include <cstdlib>
using uint = unsigned int;
inline uint32_t micros() {
    static uint32_t tick = 0;
    return tick += 1000;
}
inline void delay(unsigned) {}
inline void tight_loop_contents() {}
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))

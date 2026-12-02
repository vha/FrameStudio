#pragma once

#include <cstdint>
#include <cstring>

inline std::uint16_t toHalf(float f) {
    std::uint32_t x;
    std::memcpy(&x, &f, 4);
    const std::uint32_t sign = (x >> 16) & 0x8000, exp = (x >> 23) & 0xFF, mant = x & 0x7FFFFF;
    if (exp == 0xFF) return static_cast<std::uint16_t>(sign | 0x7C00 | (mant ? 0x200 : 0));
    const int e = static_cast<int>(exp) - 127 + 15;
    if (e >= 31) return static_cast<std::uint16_t>(sign | 0x7C00);
    if (e <= 0) return static_cast<std::uint16_t>(sign);
    return static_cast<std::uint16_t>(sign | (e << 10) | (mant >> 13));
}

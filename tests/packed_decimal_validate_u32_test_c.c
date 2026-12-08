#include <nomenza/packed_decimal_validate_u32.h>

#include <stdint.h>
#include <stdio.h>

static uint32_t state = UINT32_C(0x510e527f);

static uint32_t rng(void)
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

static int oracle(uint32_t word)
{
    const uint32_t sign = word & 15u;
    unsigned digit;

    if (sign != 12u && sign != 13u && sign != 15u) return 0;
    for (digit = 1u; digit < 8u; ++digit) {
        if (((word >> (4u * digit)) & 15u) > 9u) return 0;
    }
    return 1;
}

int main(void)
{
    uint32_t i, j, word;

    for (i = 0u; i < 8u; ++i) {
        for (j = 0u; j < 16u; ++j) {
            word = UINT32_C(0x0000000c) | (j << (4u * i));
            if (nomenza_packed_decimal_validate_u32(word) != oracle(word)) return 1;
        }
    }

    for (i = 0u; i < 16u; ++i) {
        for (j = 0u; j < 16u; ++j) {
            word = (UINT32_C(0x12345670) & ~UINT32_C(15)) | i;
            if (nomenza_packed_decimal_validate_u32(word) != oracle(word)) return 2;
            word = (UINT32_C(0x1234567c) & ~UINT32_C(0xf0)) | (j << 4u);
            if (nomenza_packed_decimal_validate_u32(word) != oracle(word)) return 3;
        }
    }

    for (i = 0u; i < 1000000u; ++i) {
        word = rng();
        if (nomenza_packed_decimal_validate_u32(word) != oracle(word)) return 4;
    }

    if (!nomenza_packed_decimal_validate_u32(UINT32_C(0x1234567c)) ||
        !nomenza_packed_decimal_validate_u32(UINT32_C(0x1234567d)) ||
        !nomenza_packed_decimal_validate_u32(UINT32_C(0x1234567f)) ||
        nomenza_packed_decimal_validate_u32(UINT32_C(0x1234567e)) ||
        nomenza_packed_decimal_validate_u32(UINT32_C(0xa234567c)) ||
        nomenza_packed_decimal_validate_u32(UINT32_C(0x12345678))) return 5;

    puts("PASS sign/digit nibble sweeps, 1M seeded words; validates signed packed decimal");
    return 0;
}

#include <stdint.h>
#include <stdio.h>
#include <nomenza/integer_unmix_u32.h>
static uint32_t mix(uint32_t x)
{
    x = (x ^ (x >> 16u)) * UINT32_C(0x21F0AAAD);
    x = (x ^ (x >> 15u)) * UINT32_C(0x735A2D97);
    return x ^ (x >> 15u);
}
static uint32_t state = UINT32_C(0x619);
static uint32_t rng(void) { state ^= state << 13u; state ^= state >> 17u; state ^= state << 5u; return state; }
static int check(uint32_t x) { return nomenza_integer_unmix_u32(mix(x)) == x && mix(nomenza_integer_unmix_u32(x)) == x; }
int main(void)
{
    for (uint32_t x = 0u; x < 65536u; ++x) if (!check(x)) return 1;
    for (uint32_t i = 0u; i < 1000000u; ++i) if (!check(rng())) return 2;
    if (!check(0u) || !check(UINT32_MAX) || !check(UINT32_C(0x21F0AAAD)) || !check(UINT32_C(0x735A2D97))) return 3;
    puts("both inverse identities: low16 exhaustive +1M seeded + constants/endpoints PASS");
    return 0;
}

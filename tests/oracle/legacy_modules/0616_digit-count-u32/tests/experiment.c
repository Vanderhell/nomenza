#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../include/pc_digit_count_u32.h"

static int check(uint32_t n)
{
    char text[16];
    int len = snprintf(text, sizeof text, "%" PRIu32, n);
    return len > 0 && pc_digit_count_u32(n) == (uint8_t)len;
}

static uint32_t state = 616u;
static uint32_t rng(void) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }

int main(void)
{
    for (uint32_t n = 0; n <= 1000000u; ++n) if (!check(n)) return 1;
    for (uint32_t i = 0; i < 1000000u; ++i) if (!check(rng())) return 2;
    for (uint32_t p = 1u; p <= 1000000000u; p *= 10u) {
        if (!check(p - 1u) || !check(p)) return 3;
        if (p == 1000000000u) break;
    }
    if (!check(UINT32_MAX)) return 4;
    puts("prefix 0..1M exhaustive +1M seeded + all decimal transitions vs snprintf length PASS");
    return 0;
}

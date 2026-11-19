#include "../../../../research/batch_0001_1000/0950_rm_residual_zigzag_u32/implementation/roundmath/pc_residual_zigzag_u32.h"
#include <stdint.h>
#include <stdio.h>
static uint32_t state = UINT32_C(0x2149B17E);
static uint32_t next_u32(void) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static uint32_t oracle(int32_t value)
{
    const int64_t wide = value;
    return value >= 0 ? (uint32_t)(wide * 2) : (uint32_t)(-wide * 2 - 1);
}
static int check(int32_t value)
{
    const uint32_t code = pc_residual_zigzag_u32(value);
    const uint32_t expected = oracle(value);
    const int64_t decoded = (code & 1u) ? -((int64_t)(code >> 1)) - 1 : (int64_t)(code >> 1);
    return code == expected && decoded == value;
}
int main(void)
{
    int32_t v;
    uint32_t i;
    if (!check(INT32_MIN) || !check(INT32_MIN + 1) || !check(-1) || !check(0) ||
        !check(1) || !check(INT32_MAX)) return 1;
    for (v = -32768; v <= 32767; ++v) if (!check(v)) return 2;
    for (i = 0; i < UINT32_C(1000000); ++i) if (!check((int32_t)next_u32())) return 3;
    puts("PASS 1,065,542 zigzag/oracle/inverse cases");
    return 0;
}

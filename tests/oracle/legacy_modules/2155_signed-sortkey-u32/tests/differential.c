#include "../../../../research/batch_0001_1000/0103_rm_binary_to_offset_i32/implementation/pc_binary_to_offset_i32.h"
#include <stdint.h>
#include <stdio.h>
static uint32_t state = UINT32_C(0x2155B17E);
static uint32_t next_u32(void) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static int check(int32_t x)
{
    const uint32_t expected = x >= 0 ? UINT32_C(0x80000000) + (uint32_t)x : UINT32_C(0x80000000) - (0u - (uint32_t)x);
    uint32_t actual = 0;
    return pc_binary_to_offset_i32(x, UINT32_C(0x80000000), &actual) && actual == expected &&
        actual == ((uint32_t)x ^ UINT32_C(0x80000000));
}
int main(void)
{
    int32_t x;
    uint32_t i;
    if (!check(INT32_MIN) || !check(INT32_MIN + 1) || !check(-1) || !check(0) || !check(1) || !check(INT32_MAX)) return 1;
    for (x = -32768; x <= 32767; ++x) if (!check(x)) return 2;
    for (i = 0; i < UINT32_C(1000000); ++i) if (!check((int32_t)next_u32())) return 3;
    puts("PASS 1,065,542 sort-key/API/oracle cases");
    return 0;
}

#include "../include/pc_signed_unfold_i32.h"
#include "../../../../research/batch_0001_1000/0950_rm_residual_zigzag_u32/implementation/roundmath/pc_residual_zigzag_u32.h"
#include <stdint.h>
#include <stdio.h>
static uint32_t state = UINT32_C(0x2150B17E);
static uint32_t next_u32(void) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static int check(uint32_t code)
{
    const int64_t expected = (code & 1u) ? -((int64_t)(code >> 1)) - 1 : (int64_t)(code >> 1);
    const int32_t value = pc_signed_unfold_i32(code);
    return (int64_t)value == expected && pc_residual_zigzag_u32(value) == code;
}
int main(void)
{
    uint32_t i;
    const uint32_t edges[] = {0u, 1u, 2u, 3u, UINT32_C(0x7FFFFFFE), UINT32_C(0x7FFFFFFF), UINT32_C(0x80000000), UINT32_MAX};
    unsigned j;
    for (j = 0; j < sizeof(edges) / sizeof(edges[0]); ++j) if (!check(edges[j])) return 1;
    for (i = 0; i < UINT32_C(65536); ++i) if (!check(i)) return 2;
    for (i = 0; i < UINT32_C(1000000); ++i) if (!check(next_u32())) return 3;
    puts("PASS 1,065,544 decode/oracle/encoder-round-trip cases");
    return 0;
}

#include "../../../../research/batch_0001_1000/0104_rm_offset_to_binary_i32/implementation/pc_offset_to_binary_i32.h"
#include <stdint.h>
#include <stdio.h>
static uint32_t state = UINT32_C(0x2144B17E);
static uint32_t next_u32(void) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static int check(uint32_t code)
{
    const int64_t exact = (int64_t)code - INT64_C(2147483648);
    int32_t binary = INT32_C(0x12345678);
    const uint32_t flipped = code ^ UINT32_C(0x80000000);
    const int32_t bit_result = flipped <= INT32_MAX ? (int32_t)flipped :
        (int32_t)(-1 - (int32_t)(UINT32_MAX - flipped));
    return pc_offset_to_binary_i32(code, UINT32_C(0x80000000), &binary) &&
        (int64_t)binary == exact && binary == bit_result;
}
int main(void)
{
    uint32_t i;
    const uint32_t edges[] = {0u, 1u, UINT32_C(0x7FFFFFFF), UINT32_C(0x80000000),
        UINT32_C(0x80000001), UINT32_MAX};
    unsigned j;
    for (j = 0; j < sizeof(edges) / sizeof(edges[0]); ++j) if (!check(edges[j])) return 1;
    for (i = 0; i < UINT32_C(65536); ++i) if (!check(i)) return 2;
    for (i = 0; i < UINT32_C(1000000); ++i) if (!check(next_u32())) return 3;
    puts("PASS 1,065,542 fixed-bias/oracle cases");
    return 0;
}

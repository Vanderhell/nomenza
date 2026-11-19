#include "../../../../research/batch_0001_1000/0104_rm_offset_to_binary_i32/implementation/pc_offset_to_binary_i32.h"
#include <stdint.h>
#include <stdio.h>
static uint32_t state = UINT32_C(0x2156B17E);
static uint32_t next_u32(void) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return state; }
static int check(uint32_t key)
{
    const int64_t expected = (int64_t)key - INT64_C(2147483648);
    int32_t result = 0;
    return pc_offset_to_binary_i32(key, UINT32_C(0x80000000), &result) && (int64_t)result == expected;
}
int main(void)
{
    uint32_t i;
    const uint32_t edge[] = {0u, 1u, UINT32_C(0x7FFFFFFF), UINT32_C(0x80000000), UINT32_C(0x80000001), UINT32_MAX};
    unsigned j;
    for (j = 0; j < sizeof(edge)/sizeof(edge[0]); ++j) if (!check(edge[j])) return 1;
    for (i = 0; i < UINT32_C(65536); ++i) if (!check(i)) return 2;
    for (i = 0; i < UINT32_C(1000000); ++i) if (!check(next_u32())) return 3;
    puts("PASS 1,065,542 sortkey decode/oracle cases");
    return 0;
}

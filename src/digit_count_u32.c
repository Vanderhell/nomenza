#include <nomenza/digit_count_u32.h>
uint8_t nomenza_digit_count_u32(uint32_t value)
{
    if (value >= 1000000000u) return 10u;
    if (value >= 100000000u) return 9u;
    if (value >= 10000000u) return 8u;
    if (value >= 1000000u) return 7u;
    if (value >= 100000u) return 6u;
    if (value >= 10000u) return 5u;
    if (value >= 1000u) return 4u;
    if (value >= 100u) return 3u;
    if (value >= 10u) return 2u;
    return 1u;
}

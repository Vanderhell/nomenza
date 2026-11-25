#include <nomenza/packed_decimal_validate_u32.h>
bool nomenza_packed_decimal_validate_u32(uint32_t packed_decimal)
{
    uint32_t i;
    uint32_t sign = packed_decimal & 0x0fu;
    if (sign != 0x0cu && sign != 0x0du && sign != 0x0fu) return false;
    for (i = 1u; i < 8u; ++i) {
        if (((packed_decimal >> (i * 4u)) & 0x0fu) > 9u) return false;
    }
    return true;
}

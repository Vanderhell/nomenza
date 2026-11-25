#include <nomenza/ones_complement_decode_i32.h>
#include <stddef.h>

bool nomenza_ones_complement_decode_i32(uint32_t encoded, int32_t *value)
{
    if (value == NULL) {
        return false;
    }
    if ((encoded & UINT32_C(0x80000000)) != 0u) {
        const uint32_t magnitude = ~encoded;
        *value = magnitude == 0u ? 0 : -(int32_t)magnitude;
    } else {
        *value = (int32_t)encoded;
    }
    return true;
}

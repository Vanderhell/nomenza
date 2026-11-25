#include <nomenza/sign_magnitude_decode_i32.h>
#include <stddef.h>

bool nomenza_sign_magnitude_decode_i32(uint32_t encoded, int32_t *value)
{
    if (value == NULL) {
        return false;
    }
    const uint32_t magnitude = encoded & UINT32_C(0x7fffffff);
    if ((encoded & UINT32_C(0x80000000)) != 0u && magnitude != 0u) {
        *value = -(int32_t)magnitude;
    } else {
        *value = (int32_t)magnitude;
    }
    return true;
}

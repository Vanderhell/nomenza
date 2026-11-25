#include <nomenza/sign_magnitude_encode_i32.h>
#include <stddef.h>

bool nomenza_sign_magnitude_encode_i32(int32_t value, uint32_t *encoded)
{
    if (encoded == NULL || value == INT32_MIN) {
        return false;
    }
    if (value < 0) {
        const uint32_t magnitude = 0u - (uint32_t)value;
        *encoded = UINT32_C(0x80000000) | magnitude;
    } else {
        *encoded = (uint32_t)value;
    }
    return true;
}

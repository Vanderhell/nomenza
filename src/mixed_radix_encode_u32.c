#include <stddef.h>
#include <nomenza/mixed_radix_encode_u32.h>
bool nomenza_mixed_radix_encode_u32(const uint32_t *digits,
                              const uint32_t *radices,
                              size_t count,
                              uint32_t *value)
{
    if (value == NULL || count > 32u ||
        (count != 0u && (digits == NULL || radices == NULL))) {
        return false;
    }
    uint32_t result = 0u;
    for (size_t i = count; i > 0u; --i) {
        const uint32_t radix = radices[i - 1u];
        const uint32_t digit = digits[i - 1u];
        if (radix < 2u || digit >= radix ||
            result > (UINT32_MAX - digit) / radix) {
            return false;
        }
        result = result * radix + digit;
    }
    *value = result;
    return true;
}

#include <stddef.h>
#include <nomenza/base_n_pack_u32.h>
bool nomenza_base_n_pack_u32(const uint32_t *digits, size_t count,
                        uint32_t base, uint32_t *packed)
{
    if (packed == NULL || base < 2u || count > 32u ||
        (count != 0u && digits == NULL)) {
        return false;
    }
    uint32_t result = 0u;
    for (size_t i = 0u; i < count; ++i) {
        const uint32_t digit = digits[i];
        if (digit >= base || result > (UINT32_MAX - digit) / base) {
            return false;
        }
        result = result * base + digit;
    }
    *packed = result;
    return true;
}

#include <stddef.h>
#include <nomenza/mixed_radix_decode_u32.h>
bool nomenza_mixed_radix_decode_u32(uint32_t value,
                              const uint32_t *radices,
                              size_t count,
                              uint32_t *digits,
                              size_t capacity)
{
    if (count > 32u || capacity < count ||
        (count != 0u && (radices == NULL || digits == NULL))) {
        return false;
    }
    if (count == 0u) {
        return value == 0u;
    }

    uint32_t cardinality = 1u;
    bool cardinality_exceeds_u32 = false;
    for (size_t i = 0u; i < count; ++i) {
        const uint32_t radix = radices[i];
        if (radix < 2u) {
            return false;
        }
        if (!cardinality_exceeds_u32) {
            if (cardinality > UINT32_MAX / radix) {
                cardinality_exceeds_u32 = true;
            } else {
                cardinality *= radix;
            }
        }
    }
    if (!cardinality_exceeds_u32 && value >= cardinality) {
        return false;
    }

    uint32_t remaining = value;
    for (size_t i = 0u; i < count; ++i) {
        digits[i] = remaining % radices[i];
        remaining /= radices[i];
    }
    return true;
}

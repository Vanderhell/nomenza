#include <stddef.h>
#include <nomenza/base_n_unpack_u32.h>
bool nomenza_base_n_unpack_u32(uint32_t packed, uint32_t base,
                          uint32_t *digits, size_t capacity,
                          size_t *digit_count)
{
    if (base < 2u || digits == NULL || digit_count == NULL) {
        return false;
    }
    size_t needed = 0u;
    uint32_t value = packed;
    do {
        ++needed;
        value /= base;
    } while (value != 0u);
    if (capacity < needed) {
        return false;
    }
    value = packed;
    for (size_t i = needed; i > 0u; --i) {
        digits[i - 1u] = value % base;
        value /= base;
    }
    *digit_count = needed;
    return true;
}

#include <nomenza/integer_unmix_u32.h>
static uint32_t undo_xor_shift_right(uint32_t value, uint32_t shift)
{
    uint32_t result = value;
    for (uint32_t amount = shift; amount < 32u; amount += shift) {
        result ^= value >> amount;
    }
    return result;
}

uint32_t nomenza_integer_unmix_u32(uint32_t value)
{
    value = undo_xor_shift_right(value, 15u);
    value *= UINT32_C(0x97132227);
    value = undo_xor_shift_right(value, 15u);
    value *= UINT32_C(0x333C4925);
    return undo_xor_shift_right(value, 16u);
}

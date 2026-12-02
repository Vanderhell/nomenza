#include <nomenza/twos_to_offset_i32.h>

bool nomenza_twos_to_offset_i32(int32_t value, uint32_t offset, uint32_t *code)
{
    uint32_t result;

    if (code == 0) {
        return false;
    }

    if (value < 0) {
        const uint32_t magnitude = UINT32_C(0) - (uint32_t)value;
        if (offset < magnitude) {
            return false;
        }
        result = offset - magnitude;
    } else {
        const uint32_t positive = (uint32_t)value;
        if (offset > UINT32_MAX - positive) {
            return false;
        }
        result = offset + positive;
    }

    *code = result;
    return true;
}

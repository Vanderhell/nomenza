#include <nomenza/signed_unfold_i32.h>
int32_t nomenza_signed_unfold_i32(uint32_t code)
{
    const uint32_t half = code >> 1;
    if ((code & 1u) == 0u) return (int32_t)half;
    return (int32_t)(-(int64_t)half - 1);
}

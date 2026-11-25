#include <nomenza/residual_zigzag_u32.h>
uint32_t nomenza_residual_zigzag_u32(int32_t residual)
{
    if (residual >= 0) return (uint32_t)residual << 1;
    return ((uint32_t)(-(int64_t)residual) << 1) - 1u;
}

#ifndef NOMENZA_MIXED_RADIX_DECODE_U32_H
#define NOMENZA_MIXED_RADIX_DECODE_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool nomenza_mixed_radix_decode_u32(uint32_t value,
                              const uint32_t *radices,
                              size_t count,
                              uint32_t *digits,
                              size_t capacity);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_MIXED_RADIX_DECODE_U32_H */

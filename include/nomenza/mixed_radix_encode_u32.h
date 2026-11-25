#ifndef NOMENZA_MIXED_RADIX_ENCODE_U32_H
#define NOMENZA_MIXED_RADIX_ENCODE_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool nomenza_mixed_radix_encode_u32(const uint32_t *digits,
                              const uint32_t *radices,
                              size_t count,
                              uint32_t *value);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_MIXED_RADIX_ENCODE_U32_H */

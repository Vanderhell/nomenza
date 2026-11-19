#ifndef RM_MIXED_RADIX_DECODE_U32_H
#define RM_MIXED_RADIX_DECODE_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_mixed_radix_decode_u32(uint32_t value,
                              const uint32_t *radices,
                              size_t count,
                              uint32_t *digits,
                              size_t capacity);
#endif

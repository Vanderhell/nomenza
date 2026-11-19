#ifndef RM_MIXED_RADIX_ENCODE_U32_H
#define RM_MIXED_RADIX_ENCODE_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_mixed_radix_encode_u32(const uint32_t *digits,
                              const uint32_t *radices,
                              size_t count,
                              uint32_t *value);
#endif

#ifndef RM_BASE_N_UNPACK_U32_H
#define RM_BASE_N_UNPACK_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
bool pc_base_n_unpack_u32(uint32_t packed, uint32_t base,
                          uint32_t *digits, size_t capacity,
                          size_t *digit_count);
#endif

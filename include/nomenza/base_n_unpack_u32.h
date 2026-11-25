#ifndef NOMENZA_BASE_N_UNPACK_U32_H
#define NOMENZA_BASE_N_UNPACK_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool nomenza_base_n_unpack_u32(uint32_t packed, uint32_t base,
                          uint32_t *digits, size_t capacity,
                          size_t *digit_count);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_BASE_N_UNPACK_U32_H */

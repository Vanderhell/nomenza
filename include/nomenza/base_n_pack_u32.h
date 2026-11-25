#ifndef NOMENZA_BASE_N_PACK_U32_H
#define NOMENZA_BASE_N_PACK_U32_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool nomenza_base_n_pack_u32(const uint32_t *digits, size_t count,
                        uint32_t base, uint32_t *packed);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_BASE_N_PACK_U32_H */

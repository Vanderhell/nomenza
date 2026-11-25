#ifndef NOMENZA_ONES_COMPLEMENT_DECODE_I32_H
#define NOMENZA_ONES_COMPLEMENT_DECODE_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool nomenza_ones_complement_decode_i32(uint32_t encoded, int32_t *value);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_ONES_COMPLEMENT_DECODE_I32_H */

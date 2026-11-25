#ifndef NOMENZA_ONES_COMPLEMENT_ENCODE_I32_H
#define NOMENZA_ONES_COMPLEMENT_ENCODE_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool nomenza_ones_complement_encode_i32(int32_t value, uint32_t *encoded);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_ONES_COMPLEMENT_ENCODE_I32_H */

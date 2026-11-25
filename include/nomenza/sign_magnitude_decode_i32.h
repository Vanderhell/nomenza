#ifndef NOMENZA_SIGN_MAGNITUDE_DECODE_I32_H
#define NOMENZA_SIGN_MAGNITUDE_DECODE_I32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

bool nomenza_sign_magnitude_decode_i32(uint32_t encoded, int32_t *value);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_SIGN_MAGNITUDE_DECODE_I32_H */

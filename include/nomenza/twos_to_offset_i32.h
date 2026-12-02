#ifndef NOMENZA_TWOS_TO_OFFSET_I32_H
#define NOMENZA_TWOS_TO_OFFSET_I32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Adds a signed two's-complement value to an unsigned bias. Returns false if
 * the mathematical result is outside uint32_t or code is NULL. On failure,
 * *code is unchanged. */
bool nomenza_twos_to_offset_i32(int32_t value, uint32_t offset, uint32_t *code);

#ifdef __cplusplus
}
#endif

#endif

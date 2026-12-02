#ifndef NOMENZA_OFFSET_TO_TWOS_I32_H
#define NOMENZA_OFFSET_TO_TWOS_I32_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Subtracts an unsigned bias from code and returns the signed difference.
 * Returns false if the mathematical result is outside int32_t or binary is
 * NULL. On failure, *binary is unchanged. */
bool nomenza_offset_to_twos_i32(uint32_t code, uint32_t offset, int32_t *binary);

#ifdef __cplusplus
}
#endif

#endif

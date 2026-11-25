#ifndef NOMENZA_PACKED_DECIMAL_SIGN_U32_H
#define NOMENZA_PACKED_DECIMAL_SIGN_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Return the raw IBM MQ packed-decimal sign nibble (C, D, or F). */
bool nomenza_packed_decimal_sign_u32(uint32_t packed_decimal, uint8_t *sign_nibble);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_PACKED_DECIMAL_SIGN_U32_H */

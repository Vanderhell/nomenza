#ifndef NOMENZA_PACKED_DECIMAL_VALIDATE_U32_H
#define NOMENZA_PACKED_DECIMAL_VALIDATE_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* IBM MQ packed-decimal integer: seven digit nibbles, sign C/D/F in low nibble. */
bool nomenza_packed_decimal_validate_u32(uint32_t packed_decimal);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_PACKED_DECIMAL_VALIDATE_U32_H */

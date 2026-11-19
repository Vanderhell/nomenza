#ifndef RM_PACKED_DECIMAL_VALIDATE_U32_H
#define RM_PACKED_DECIMAL_VALIDATE_U32_H
#include <stdbool.h>
#include <stdint.h>

/* IBM MQ packed-decimal integer: seven digit nibbles, sign C/D/F in low nibble. */
bool pc_packed_decimal_validate_u32(uint32_t packed_decimal);
#endif

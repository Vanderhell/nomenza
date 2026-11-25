#ifndef RM_PACKED_DECIMAL_SIGN_U32_H
#define RM_PACKED_DECIMAL_SIGN_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Return the raw IBM MQ packed-decimal sign nibble (C, D, or F). */
bool pc_packed_decimal_sign_u32(uint32_t packed_decimal, uint8_t *sign_nibble);
#endif

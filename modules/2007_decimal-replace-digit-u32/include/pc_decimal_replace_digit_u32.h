#ifndef RM_DECIMAL_REPLACE_DIGIT_U32_H
#define RM_DECIMAL_REPLACE_DIGIT_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Replace units-indexed decimal position 0..9; invalid/overflow fails transactionally. */
bool pc_decimal_replace_digit_u32(uint32_t value,uint8_t index,uint8_t digit,uint32_t *result);
#endif

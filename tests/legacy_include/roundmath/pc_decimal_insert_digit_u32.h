#ifndef RM_DECIMAL_INSERT_DIGIT_U32_H
#define RM_DECIMAL_INSERT_DIGIT_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Insert digit at units-indexed gap 0..decimal_digit_count(value); fail transactionally on invalid/overflow. */
bool pc_decimal_insert_digit_u32(uint32_t value,uint8_t index,uint8_t digit,uint32_t *result);
#endif

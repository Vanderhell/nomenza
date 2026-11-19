#ifndef RM_DECIMAL_DIGIT_EXTRACT_U32_H
#define RM_DECIMAL_DIGIT_EXTRACT_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Extract decimal digit at units-based index 0..9; leading decimal zeroes included.
 * Indices >9 and null output fail without changing output. */
bool pc_decimal_digit_extract_u32(uint32_t value,uint8_t index,uint8_t *digit);
#endif

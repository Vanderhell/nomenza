#ifndef NOMENZA_DECIMAL_DIGIT_EXTRACT_U32_H
#define NOMENZA_DECIMAL_DIGIT_EXTRACT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Extract decimal digit at units-based index 0..9; leading decimal zeroes included.
 * Indices >9 and null output fail without changing output. */
bool nomenza_decimal_digit_extract_u32(uint32_t value,uint8_t index,uint8_t *digit);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_DECIMAL_DIGIT_EXTRACT_U32_H */

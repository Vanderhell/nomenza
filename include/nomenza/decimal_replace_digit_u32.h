#ifndef NOMENZA_DECIMAL_REPLACE_DIGIT_U32_H
#define NOMENZA_DECIMAL_REPLACE_DIGIT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Replace units-indexed decimal position 0..9; invalid/overflow fails transactionally. */
bool nomenza_decimal_replace_digit_u32(uint32_t value,uint8_t index,uint8_t digit,uint32_t *result);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_DECIMAL_REPLACE_DIGIT_U32_H */

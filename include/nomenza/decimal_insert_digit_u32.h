#ifndef NOMENZA_DECIMAL_INSERT_DIGIT_U32_H
#define NOMENZA_DECIMAL_INSERT_DIGIT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Insert digit at units-indexed gap 0..decimal_digit_count(value); fail transactionally on invalid/overflow. */
bool nomenza_decimal_insert_digit_u32(uint32_t value,uint8_t index,uint8_t digit,uint32_t *result);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_DECIMAL_INSERT_DIGIT_U32_H */

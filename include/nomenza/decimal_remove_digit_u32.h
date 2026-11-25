#ifndef NOMENZA_DECIMAL_REMOVE_DIGIT_U32_H
#define NOMENZA_DECIMAL_REMOVE_DIGIT_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Remove units-indexed decimal digit; invalid position/null result fails without writing. */
bool nomenza_decimal_remove_digit_u32(uint32_t value,uint8_t index,uint32_t *result);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_DECIMAL_REMOVE_DIGIT_U32_H */

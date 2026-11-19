#ifndef RM_DECIMAL_REMOVE_DIGIT_U32_H
#define RM_DECIMAL_REMOVE_DIGIT_U32_H
#include <stdbool.h>
#include <stdint.h>
/* Remove units-indexed decimal digit; invalid position/null result fails without writing. */
bool pc_decimal_remove_digit_u32(uint32_t value,uint8_t index,uint32_t *result);
#endif

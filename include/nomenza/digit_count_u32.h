#ifndef NOMENZA_DIGIT_COUNT_U32_H
#define NOMENZA_DIGIT_COUNT_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Return the number of base-10 digits; zero has one digit. */
uint8_t nomenza_digit_count_u32(uint32_t value);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_DIGIT_COUNT_U32_H */

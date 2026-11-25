#ifndef NOMENZA_ASCII_PAIR_TO_BCD_U32_H
#define NOMENZA_ASCII_PAIR_TO_BCD_U32_H
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


/* Convert two ASCII digits to BCD in the low byte of a uint32 result. */
bool nomenza_ascii_pair_to_bcd_u32(const char ascii_pair[2], uint32_t *packed_bcd);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_ASCII_PAIR_TO_BCD_U32_H */

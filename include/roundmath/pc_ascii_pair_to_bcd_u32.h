#ifndef RM_ASCII_PAIR_TO_BCD_U32_H
#define RM_ASCII_PAIR_TO_BCD_U32_H
#include <stdbool.h>
#include <stdint.h>

/* Convert two ASCII digits to BCD in the low byte of a uint32 result. */
bool pc_ascii_pair_to_bcd_u32(const char ascii_pair[2], uint32_t *packed_bcd);
#endif

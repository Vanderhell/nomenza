#ifndef RM_BCD_VALIDATE_U32_H
#define RM_BCD_VALIDATE_U32_H
#include <stdbool.h>
#include <stdint.h>

/* True exactly when all eight packed BCD nibbles are in 0..9. */
bool pc_bcd_validate_u32(uint32_t packed_bcd);
#endif

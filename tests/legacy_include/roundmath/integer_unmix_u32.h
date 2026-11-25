#ifndef RM_INTEGER_UNMIX_U32_H
#define RM_INTEGER_UNMIX_U32_H
#include <stdint.h>
/* Invert the 32-bit bijective mixer used by pc_splitmix32_step. */
uint32_t pc_integer_unmix_u32(uint32_t value);
#endif

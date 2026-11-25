#ifndef NOMENZA_INTEGER_UNMIX_U32_H
#define NOMENZA_INTEGER_UNMIX_U32_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Invert the associated bijective 32-bit mixer modulo 2^32. */
uint32_t nomenza_integer_unmix_u32(uint32_t value);

#ifdef __cplusplus
}
#endif

#endif /* NOMENZA_INTEGER_UNMIX_U32_H */


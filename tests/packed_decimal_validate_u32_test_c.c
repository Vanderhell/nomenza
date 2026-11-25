#include <nomenza/packed_decimal_validate_u32.h>
#include "nomenza_bcd_validate_u32.h"
#include <stdint.h>
#include <stdio.h>
static uint32_t state=0x510e527fu;
static uint32_t rng(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int oracle(uint32_t w){uint32_t sign=w&15u;unsigned i;if(sign!=12u&&sign!=13u&&sign!=15u)return 0;for(i=1u;i<8u;++i)if(((w>>(4u*i))&15u)>9u)return 0;return 1;}
int main(void){uint32_t i,j,w;for(i=0;i<8u;++i)for(j=0;j<16u;++j){w=0x0000000cu|(j<<(4u*i));if(nomenza_packed_decimal_validate_u32(w)!=oracle(w))return 1;}for(i=0;i<16u;++i)for(j=0;j<16u;++j){w=(0x12345670u&~15u)|i;if(nomenza_packed_decimal_validate_u32(w)!=oracle(w))return 2;w=(0x1234567cu&~0xf0u)|(j<<4u);if(nomenza_packed_decimal_validate_u32(w)!=oracle(w))return 3;}for(i=0;i<1000000u;++i){w=rng();if(nomenza_packed_decimal_validate_u32(w)!=oracle(w))return 4;}if(!nomenza_packed_decimal_validate_u32(0x1234567cu)||!nomenza_packed_decimal_validate_u32(0x1234567du)||!nomenza_packed_decimal_validate_u32(0x1234567fu)||nomenza_packed_decimal_validate_u32(0x1234567eu)||nomenza_packed_decimal_validate_u32(0xa234567cu)||nomenza_packed_decimal_validate_u32(0x12345678u))return 5;if(nomenza_bcd_validate_u32(0x1234567cu)||nomenza_packed_decimal_validate_u32(0x12345678u))return 6;puts("PASS sign/digit nibble sweeps, 1M seeded words; distinguishes signed packed decimal from unsigned BCD");return 0;}

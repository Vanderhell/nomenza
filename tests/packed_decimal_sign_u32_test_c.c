#include <nomenza/packed_decimal_sign_u32.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t state=0x1f83d9abu;
static uint32_t rng(void){state^=state<<13;state^=state>>17;state^=state<<5;return state;}
static int oracle(uint32_t w,uint8_t *s){uint32_t sign=w&15u;unsigned i;if(sign!=12u&&sign!=13u&&sign!=15u)return 0;for(i=1u;i<8u;++i)if(((w>>(4u*i))&15u)>9u)return 0;*s=(uint8_t)sign;return 1;}
static int check(uint32_t w){uint8_t a=77u,b=77u;int x=nomenza_packed_decimal_sign_u32(w,&a),y=oracle(w,&b);return x==y&&(!x||a==b)&&(x||a==77u);}
int main(void){uint32_t i,j,w;for(i=0;i<16u;++i)for(j=0;j<16u;++j){w=(0x12345670u&~15u)|i;if(!check(w))return 1;w=(0x1234567cu&~0xf0u)|(j<<4u);if(!check(w))return 2;}for(i=0;i<1000000u;++i)if(!check(rng()))return 3;if(!check(0x0000000cu)||!check(0x0000000du)||!check(0x0000000fu)||!check(0x1234567eu)||nomenza_packed_decimal_sign_u32(0x1234567cu,0))return 4;puts("PASS sign/digit nibble sweeps, signed/unsigned zero, 1M seeded words");return 0;}

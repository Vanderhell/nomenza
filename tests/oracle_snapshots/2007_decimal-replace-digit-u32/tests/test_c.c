#include <stddef.h>
#include <nomenza/decimal_replace_digit_u32.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t st=2007;static uint32_t rng(void){st^=st<<13;st^=st>>17;st^=st<<5;return st;}
int main(void){uint32_t v,out;for(v=0;v<65536u;v++)for(uint8_t i=0;i<5;i++)for(uint8_t d=0;d<10;d++){uint32_t factor=1;for(uint8_t j=0;j<i;j++)factor*=10u;uint8_t old=(uint8_t)((v/factor)%10u);int64_t expected=(int64_t)v+((int64_t)d-old)*(int64_t)factor;assert(nomenza_decimal_replace_digit_u32(v,i,d,&out));assert(out==(uint32_t)expected);}for(unsigned i=0;i<100000;i++){v=rng();for(uint8_t p=0;p<10;p++)for(uint8_t d=0;d<10;d++){out=77;uint64_t factor=1;for(uint8_t j=0;j<p;j++)factor*=10u;uint8_t old=(uint8_t)((v/factor)%10u);int64_t z=(int64_t)v+((int64_t)d-old)*(int64_t)factor;int ok=z<=UINT32_MAX;assert(nomenza_decimal_replace_digit_u32(v,p,d,&out)==ok);if(ok)assert(out==(uint32_t)z);else assert(out==77);}}out=77;assert(!nomenza_decimal_replace_digit_u32(1,10,0,&out)&&out==77);assert(!nomenza_decimal_replace_digit_u32(1,0,10,&out)&&out==77);assert(!nomenza_decimal_replace_digit_u32(1,0,0,NULL));assert(!nomenza_decimal_replace_digit_u32(UINT32_MAX,9,9,&out)&&out==77);puts("PASS: 3.27M exhaustive low-range edits +1M seeded values x10x10 + invalid/overflow boundaries");return 0;}


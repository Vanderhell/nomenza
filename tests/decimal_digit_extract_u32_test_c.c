#include <stddef.h>
#include <nomenza/decimal_digit_extract_u32.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t st=1987u;static uint32_t rng(void){st^=st<<13;st^=st>>17;st^=st<<5;return st;}
static uint8_t ref(uint32_t v,unsigned i){while(i--)v/=10u;return (uint8_t)(v%10u);}
int main(void){unsigned i,d,t,cases=0;uint8_t out;uint32_t p=1;for(i=0;i<10;i++){for(d=0;d<10;d++){if((uint64_t)d*p<=UINT32_MAX){uint32_t v=d*p;assert(nomenza_decimal_digit_extract_u32(v,(uint8_t)i,&out)&&out==d);cases++;}}p*=10u;}out=77;assert(!nomenza_decimal_digit_extract_u32(123,10,&out)&&out==77);assert(!nomenza_decimal_digit_extract_u32(123,0,NULL));for(t=0;t<100000;t++){uint32_t v=rng();for(i=0;i<10;i++){assert(nomenza_decimal_digit_extract_u32(v,(uint8_t)i,&out));assert(out==ref(v,i));}}assert(nomenza_decimal_digit_extract_u32(UINT32_MAX,9,&out)&&out==4);printf("PASS: %u valid digit-position cases + 100000 seeded values x 10 positions\n",cases);return 0;}

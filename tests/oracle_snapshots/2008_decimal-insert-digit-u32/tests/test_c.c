#include <stddef.h>
#include <nomenza/decimal_insert_digit_u32.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t st=2008;static uint32_t rng(void){st^=st<<13;st^=st>>17;st^=st<<5;return st;}
static uint8_t decimal_digits(uint32_t v){uint8_t n=1u;while(v>=10u){v/=10u;++n;}return n;}
static int ref(uint32_t v,uint8_t index,uint8_t digit,uint32_t *out){char s[11],r[12];unsigned n=0,k=0;uint32_t x=v;if(digit>9u)return 0;do{s[n++]=(char)('0'+x%10u);x/=10u;}while(x);if(index>n)return 0;for(unsigned i=0;i<n;i++){if(i==n-index)r[k++]=(char)('0'+digit);r[k++]=s[n-1u-i];}if(index==0u)r[k++]=(char)('0'+digit);r[k]='\0';uint64_t z=0;for(unsigned i=0;i<k;i++)z=z*10u+(unsigned)(r[i]-'0');if(z>UINT32_MAX)return 0;*out=(uint32_t)z;return 1;}
int main(void){uint32_t v,out,expected;for(v=0;v<65536u;v++){uint8_t n=decimal_digits(v);for(uint8_t p=0;p<=n;p++)for(uint8_t d=0;d<10;d++){int a=nomenza_decimal_insert_digit_u32(v,p,d,&out),b=ref(v,p,d,&expected);assert(a==b);if(a)assert(out==expected);}}for(unsigned i=0;i<100000u;i++){v=rng();uint8_t n=decimal_digits(v);for(uint8_t p=0;p<=n;p++)for(uint8_t d=0;d<10;d++){out=77;int a=nomenza_decimal_insert_digit_u32(v,p,d,&out),b=ref(v,p,d,&expected);assert(a==b);if(a)assert(out==expected);else assert(out==77);}}assert(!nomenza_decimal_insert_digit_u32(UINT32_MAX,0,9,&out));assert(!nomenza_decimal_insert_digit_u32(123,4,1,&out));assert(!nomenza_decimal_insert_digit_u32(1,0,10,&out));assert(!nomenza_decimal_insert_digit_u32(1,0,1,NULL));puts("PASS: exhaustive uint16 insertions +100000 seeded uint32s at all valid gaps/digits; invalid/overflow edges");return 0;}

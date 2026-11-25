#include <stddef.h>
#include <nomenza/decimal_remove_digit_u32.h>
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
static uint32_t st=2009;static uint32_t rng(void){st^=st<<13;st^=st>>17;st^=st<<5;return st;}
static uint8_t decimal_digits(uint32_t v){uint8_t n=1u;while(v>=10u){v/=10u;++n;}return n;}
static int ref(uint32_t v,uint8_t index,uint32_t *out){char s[11];unsigned n=0,k=0;uint32_t x=v;if(index>=decimal_digits(v))return 0;do{s[n++]=(char)('0'+x%10u);x/=10u;}while(x);char t[11];for(unsigned i=0;i<n;i++)if(i!=n-1u-index)t[k++]=s[n-1u-i];t[k]='\0';uint32_t z=0;for(unsigned i=0;i<k;i++)z=z*10u+(uint32_t)(t[i]-'0');*out=z;return 1;}
int main(void){uint32_t v,out,expected;for(v=0;v<65536u;v++){uint8_t n=decimal_digits(v);for(uint8_t p=0;p<n;p++){int a=nomenza_decimal_remove_digit_u32(v,p,&out),b=ref(v,p,&expected);assert(a==b);if(a)assert(out==expected);}}for(unsigned i=0;i<100000u;i++){v=rng();uint8_t n=decimal_digits(v);for(uint8_t p=0;p<n;p++){out=77;int a=nomenza_decimal_remove_digit_u32(v,p,&out),b=ref(v,p,&expected);assert(a==b);if(a)assert(out==expected);}}assert(!nomenza_decimal_remove_digit_u32(0,1,&out));assert(!nomenza_decimal_remove_digit_u32(1,1,&out));assert(!nomenza_decimal_remove_digit_u32(1,0,NULL));puts("PASS: exhaustive uint16 all positions +100000 seeded uint32 all positions + invalid boundaries");return 0;}



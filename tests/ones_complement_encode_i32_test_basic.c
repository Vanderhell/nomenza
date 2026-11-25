#include <nomenza/ones_complement_encode_i32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
 uint32_t out=0x12345678u;
 CHECK(nomenza_ones_complement_encode_i32(0,&out) && out==0u);
 CHECK(nomenza_ones_complement_encode_i32(1,&out) && out==1u);
 CHECK(nomenza_ones_complement_encode_i32(-1,&out) && out==0xfffffffeu);
 CHECK(nomenza_ones_complement_encode_i32(INT32_MAX,&out) && out==0x7fffffffu);
 CHECK(nomenza_ones_complement_encode_i32(-INT32_MAX,&out) && out==0x80000000u);
 CHECK(!nomenza_ones_complement_encode_i32(INT32_MIN,&out) && out==0x80000000u);
 CHECK(!nomenza_ones_complement_encode_i32(-1,0));
 return 0;
}

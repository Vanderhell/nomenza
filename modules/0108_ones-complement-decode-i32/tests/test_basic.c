#include "../include/pc_ones_complement_decode_i32.h"
#include "../../0107_rm_ones_complement_encode_i32/implementation/pc_ones_complement_encode_i32.h"
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
 int32_t out=123;
 CHECK(pc_ones_complement_decode_i32(0u,&out)&&out==0);
 CHECK(pc_ones_complement_decode_i32(UINT32_MAX,&out)&&out==0);
 CHECK(pc_ones_complement_decode_i32(1u,&out)&&out==1);
 CHECK(pc_ones_complement_decode_i32(0xfffffffeu,&out)&&out==-1);
 CHECK(pc_ones_complement_decode_i32(0x7fffffffu,&out)&&out==INT32_MAX);
 CHECK(pc_ones_complement_decode_i32(0x80000000u,&out)&&out==-INT32_MAX);
 CHECK(!pc_ones_complement_decode_i32(0u,0));
 for(int32_t x=-32767;x<=32767;++x){uint32_t enc=0;CHECK(pc_ones_complement_encode_i32(x,&enc));CHECK(pc_ones_complement_decode_i32(enc,&out)&&out==x);}
 return 0;
}

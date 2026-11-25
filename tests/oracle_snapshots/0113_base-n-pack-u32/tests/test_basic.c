#include <nomenza/base_n_pack_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
 uint32_t out=0xdeadbeefu;
 const uint32_t decimal[]={1u,2u,3u,4u};
 const uint32_t binary[]={1u,0u,1u,1u};
 const uint32_t zeros[32]={0};
 const uint32_t bad[]={1u,10u};
 const uint32_t maximum[]={4u,2u,9u,4u,9u,6u,7u,2u,9u,5u};
 CHECK(nomenza_base_n_pack_u32(0,0u,10u,&out)&&out==0u);
 CHECK(nomenza_base_n_pack_u32(decimal,4u,10u,&out)&&out==1234u);
 CHECK(nomenza_base_n_pack_u32(binary,4u,2u,&out)&&out==11u);
 CHECK(nomenza_base_n_pack_u32(zeros,32u,2u,&out)&&out==0u);
 CHECK(nomenza_base_n_pack_u32(maximum,10u,10u,&out)&&out==UINT32_MAX);
 {const uint32_t overflow[]={4u,2u,9u,4u,9u,6u,7u,2u,9u,6u};CHECK(!nomenza_base_n_pack_u32(overflow,10u,10u,&out)&&out==UINT32_MAX);}
 out=0x55u; CHECK(!nomenza_base_n_pack_u32(bad,2u,10u,&out)&&out==0x55u);
 CHECK(!nomenza_base_n_pack_u32(decimal,4u,1u,&out)&&out==0x55u);
 CHECK(!nomenza_base_n_pack_u32(decimal,33u,10u,&out)&&out==0x55u);
 CHECK(!nomenza_base_n_pack_u32(0,1u,10u,&out));
 CHECK(!nomenza_base_n_pack_u32(decimal,4u,10u,0));
 return 0;
}

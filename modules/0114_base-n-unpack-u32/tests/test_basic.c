#include "../include/pc_base_n_unpack_u32.h"
#include "../../0113_rm_base_n_pack_u32/implementation/pc_base_n_pack_u32.h"
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
 uint32_t d[32]={0}; size_t count=77u;
 CHECK(pc_base_n_unpack_u32(0u,10u,d,32u,&count)&&count==1u&&d[0]==0u);
 CHECK(pc_base_n_unpack_u32(1234u,10u,d,32u,&count)&&count==4u&&d[0]==1u&&d[1]==2u&&d[2]==3u&&d[3]==4u);
 CHECK(pc_base_n_unpack_u32(UINT32_MAX,2u,d,32u,&count)&&count==32u);
 {uint32_t x=0;CHECK(pc_base_n_pack_u32(d,count,2u,&x)&&x==UINT32_MAX);}
 count=77u; d[0]=0xabcdef01u;
 CHECK(!pc_base_n_unpack_u32(1234u,10u,d,3u,&count)&&count==77u&&d[0]==0xabcdef01u);
 CHECK(!pc_base_n_unpack_u32(1u,1u,d,32u,&count)&&count==77u);
 CHECK(!pc_base_n_unpack_u32(1u,10u,0,32u,&count)&&count==77u);
 CHECK(!pc_base_n_unpack_u32(1u,10u,d,32u,0));
 return 0;
}

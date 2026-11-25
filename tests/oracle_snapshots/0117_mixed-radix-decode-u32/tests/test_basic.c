#include <nomenza/mixed_radix_decode_u32.h>
#include <nomenza/mixed_radix_encode_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
 uint32_t out[32],binary_radices[32];
 const uint32_t r1[]={10u,10u,10u},d1[]={3u,2u,1u};
 const uint32_t r2[]={2u,3u,4u},d2[]={1u,2u,3u};
 {uint32_t value=0;CHECK(nomenza_mixed_radix_encode_u32(d1,r1,3u,&value)&&value==123u);}
 CHECK(nomenza_mixed_radix_decode_u32(123u,r1,3u,out,32u)&&out[0]==3u&&out[1]==2u&&out[2]==1u);
 CHECK(nomenza_mixed_radix_decode_u32(23u,r2,3u,out,32u)&&out[0]==1u&&out[1]==2u&&out[2]==3u);
 for(unsigned i=0;i<32;++i)binary_radices[i]=2u;
 CHECK(nomenza_mixed_radix_decode_u32(UINT32_MAX,binary_radices,32u,out,32u));
 for(unsigned i=0;i<32;++i)CHECK(out[i]==1u);
 {uint32_t badr[]={2u,3u};uint32_t sentinel[]={0x55u,0x66u};CHECK(!nomenza_mixed_radix_decode_u32(6u,badr,2u,sentinel,2u)&&sentinel[0]==0x55u&&sentinel[1]==0x66u);}
 {uint32_t invalid[]={1u,3u};CHECK(!nomenza_mixed_radix_decode_u32(0u,invalid,2u,out,32u));}
 CHECK(!nomenza_mixed_radix_decode_u32(0u,r2,3u,out,2u));
 CHECK(!nomenza_mixed_radix_decode_u32(1u,0,1u,out,32u));
 CHECK(!nomenza_mixed_radix_decode_u32(1u,r2,1u,0,1u));
 CHECK(nomenza_mixed_radix_decode_u32(0u,0,0u,0,0u));
 CHECK(!nomenza_mixed_radix_decode_u32(1u,0,0u,0,0u));
 {uint32_t value=0;CHECK(nomenza_mixed_radix_encode_u32(d2,r2,3u,&value)&&value==23u);CHECK(nomenza_mixed_radix_decode_u32(value,r2,3u,out,32u));CHECK(out[0]==d2[0]&&out[1]==d2[1]&&out[2]==d2[2]);}
 return 0;
}

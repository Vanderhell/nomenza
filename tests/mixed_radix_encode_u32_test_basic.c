#include <nomenza/mixed_radix_encode_u32.h>
#include <stdint.h>
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"failed line %d\n",__LINE__); return 1; } } while (0)
int main(void)
{
 uint32_t out=0xdeadbeefu;
 const uint32_t d1[]={3u,2u,1u},r1[]={10u,10u,10u};
 const uint32_t d2[]={1u,2u,3u},r2[]={2u,3u,4u};
 const uint32_t bad[]={1u,3u},rbad[]={2u,3u};
 uint32_t ones[32],twos[32];for(unsigned i=0;i<32;++i){ones[i]=1u;twos[i]=2u;}
 CHECK(nomenza_mixed_radix_encode_u32(0,0,0u,&out)&&out==0u);
 CHECK(nomenza_mixed_radix_encode_u32(d1,r1,3u,&out)&&out==123u);
 CHECK(nomenza_mixed_radix_encode_u32(d2,r2,3u,&out)&&out==23u);
 CHECK(nomenza_mixed_radix_encode_u32(ones,twos,32u,&out)&&out==UINT32_MAX);
 CHECK(!nomenza_mixed_radix_encode_u32(bad,rbad,2u,&out)&&out==UINT32_MAX);
 {const uint32_t dd[]={1u,1u},rr[]={UINT32_MAX,2u};CHECK(!nomenza_mixed_radix_encode_u32(dd,rr,2u,&out)&&out==UINT32_MAX);}
 CHECK(!nomenza_mixed_radix_encode_u32(d1,r1,33u,&out));
 CHECK(!nomenza_mixed_radix_encode_u32(d1,0,3u,&out));
 CHECK(!nomenza_mixed_radix_encode_u32(d1,r1,3u,0));
 return 0;
}

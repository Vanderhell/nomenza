#include <stddef.h>
#include <nomenza/ascii_pair_to_bcd_u32.h>
#include <stdint.h>
#include <stdio.h>
static int oracle(unsigned a,unsigned b,uint32_t *out){if(a<'0'||a>'9'||b<'0'||b>'9')return 0;*out=((a-'0')<<4)|(b-'0');return 1;}
static int check(unsigned a,unsigned b){char pair[2]={(char)a,(char)b};uint32_t got=77u,want=77u;int x=nomenza_ascii_pair_to_bcd_u32(pair,&got),y=oracle(a,b,&want);return x==y&&(!x||got==want)&&(x||got==77u);}
int main(void){unsigned a,b;uint32_t out;for(a=0;a<256u;++a)for(b=0;b<256u;++b)if(!check(a,b))return 1;if(!nomenza_ascii_pair_to_bcd_u32("00",&out)||out!=0u||!nomenza_ascii_pair_to_bcd_u32("09",&out)||out!=9u||!nomenza_ascii_pair_to_bcd_u32("99",&out)||out!=0x99u)return 2;if(nomenza_ascii_pair_to_bcd_u32(0,&out)||nomenza_ascii_pair_to_bcd_u32("00",0))return 3;puts("PASS all 65,536 byte pairs, endpoints, null pointers");return 0;}

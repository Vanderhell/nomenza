#include <nomenza/decimal_digit_extract_u32.h>
bool nomenza_decimal_digit_extract_u32(uint32_t value,uint8_t index,uint8_t *digit){unsigned i;if(digit==0||index>9u)return false;for(i=0u;i<index;++i)value/=10u;*digit=(uint8_t)(value%10u);return true;}

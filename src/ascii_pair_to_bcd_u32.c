#include <nomenza/ascii_pair_to_bcd_u32.h>
bool nomenza_ascii_pair_to_bcd_u32(const char ascii_pair[2], uint32_t *packed_bcd)
{
    unsigned char tens;
    unsigned char units;
    if (ascii_pair == 0 || packed_bcd == 0) return false;
    tens = (unsigned char)ascii_pair[0];
    units = (unsigned char)ascii_pair[1];
    if (tens < (unsigned char)'0' || tens > (unsigned char)'9' ||
        units < (unsigned char)'0' || units > (unsigned char)'9') return false;
    *packed_bcd = ((uint32_t)(tens - (unsigned char)'0') << 4u) |
                  (uint32_t)(units - (unsigned char)'0');
    return true;
}

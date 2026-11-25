#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <nomenza/base_n_unpack_u32.h>
#include <nomenza/integer_unmix_u32.h>
#include <nomenza/mixed_radix_decode_u32.h>
#include <nomenza/mixed_radix_encode_u32.h>
#include <nomenza/ones_complement_decode_i32.h>
#include <nomenza/sign_magnitude_decode_i32.h>
#include <nomenza/signed_unfold_i32.h>
#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "check failed at %s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static uint32_t next_u32(uint32_t *state)
{
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static uint32_t mixer_reference(uint32_t x)
{
    /* Forward 32-bit mixer; independent of the production inverse routine. */
    x ^= x >> 16;
    x *= UINT32_C(0x21f0aaad);
    x ^= x >> 15;
    x *= UINT32_C(0x735a2d97);
    x ^= x >> 15;
    return x;
}

int main(void)
{
    uint32_t seed = UINT32_C(0xa57c3e19);
    uint32_t i;
    for (i = 0u; i < 100000u; ++i) {
        uint32_t value = next_u32(&seed);
        uint32_t base = next_u32(&seed) % 15u + 2u;
        uint32_t expected[32], actual[32];
        size_t count = 0u, expected_count = 0u, j;
        uint32_t remaining = value;
        do {
            expected[expected_count++] = remaining % base;
            remaining /= base;
        } while (remaining != 0u);
        CHECK(nomenza_base_n_unpack_u32(value, base, actual, 32u, &count));
        CHECK(count == expected_count);
        for (j = 0u; j < count; ++j) CHECK(actual[j] == expected[count - 1u - j]);
        {
            size_t unchanged = 777u;
            uint32_t canary[32];
            size_t k;
            for (k = 0u; k < 32u; ++k) canary[k] = UINT32_C(0xcccccccc);
            CHECK(!nomenza_base_n_unpack_u32(value, base, canary, expected_count - 1u, &unchanged));
            CHECK(unchanged == 777u);
            for (k = 0u; k < 32u; ++k) CHECK(canary[k] == UINT32_C(0xcccccccc));
        }
    }

    for (i = 0u; i < 100000u; ++i) {
        uint32_t radices[4], digits[4], decoded[4];
        uint64_t cardinality = 1u;
        uint32_t encoded = 0u, value;
        size_t j;
        for (j = 0u; j < 4u; ++j) {
            radices[j] = next_u32(&seed) % 16u + 2u;
            cardinality *= radices[j];
        }
        value = next_u32(&seed) % (uint32_t)cardinality;
        {
            uint32_t remaining = value;
            for (j = 0u; j < 4u; ++j) {
                decoded[j] = remaining % radices[j];
                remaining /= radices[j];
            }
        }
        CHECK(nomenza_mixed_radix_decode_u32(value, radices, 4u, digits, 4u));
        CHECK(memcmp(digits, decoded, sizeof digits) == 0);
        CHECK(nomenza_mixed_radix_encode_u32(digits, radices, 4u, &encoded));
        CHECK(encoded == value);
        {
            uint32_t canary[4] = { 10u, 11u, 12u, 13u };
            CHECK(!nomenza_mixed_radix_decode_u32(value, radices, 4u, canary, 3u));
            CHECK(canary[0] == 10u && canary[1] == 11u && canary[2] == 12u && canary[3] == 13u);
        }
    }

    for (i = 0u; i < 100000u; ++i) {
        uint32_t code = next_u32(&seed);
        uint32_t magnitude = code & UINT32_C(0x7fffffff);
        int32_t got = INT32_C(0x12345678);
        int32_t expected_sm = (code & UINT32_C(0x80000000)) != 0u && magnitude != 0u ?
                              -(int32_t)magnitude : (int32_t)magnitude;
        uint32_t inverted = ~code;
        int32_t expected_oc = (code & UINT32_C(0x80000000)) != 0u ?
                              (inverted == 0u ? 0 : -(int32_t)inverted) : (int32_t)code;
        CHECK(nomenza_sign_magnitude_decode_i32(code, &got) && got == expected_sm);
        CHECK(nomenza_ones_complement_decode_i32(code, &got) && got == expected_oc);
        CHECK(nomenza_signed_unfold_i32(code) == ((code & 1u) == 0u ?
              (int32_t)(code >> 1) : (int32_t)(-(int64_t)(code >> 1) - 1)));
        CHECK(mixer_reference(nomenza_integer_unmix_u32(code)) == code);
    }
    {
        int32_t out = 42;
        uint32_t digit = 99u;
        size_t count = 88u;
        CHECK(!nomenza_sign_magnitude_decode_i32(0u, NULL));
        CHECK(!nomenza_ones_complement_decode_i32(0u, NULL));
        CHECK(!nomenza_base_n_unpack_u32(123u, 1u, &digit, 1u, &count));
        CHECK(digit == 99u && count == 88u);
        CHECK(!nomenza_base_n_unpack_u32(123u, 10u, &digit, 1u, &count));
        CHECK(digit == 99u && count == 88u);
        CHECK(!nomenza_mixed_radix_decode_u32(0u, NULL, 1u, &digit, 1u));
        CHECK(nomenza_signed_unfold_i32(0u) == 0);
        CHECK(nomenza_signed_unfold_i32(UINT32_MAX) == INT32_MIN);
        (void)out;
    }
    return 0;
}

#include <nomenza/offset_to_twos_i32.h>
#include <nomenza/twos_to_offset_i32.h>

#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #condition); \
        return 1; \
    } \
} while (0)

static uint32_t rng_state = UINT32_C(0xB17E2143);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int32_t u32_as_i32(uint32_t value)
{
    if (value <= (uint32_t)INT32_MAX) {
        return (int32_t)value;
    }
    return (int32_t)(-1 - (int32_t)(UINT32_MAX - value));
}

static int check_encode(int32_t value, uint32_t offset)
{
    const int64_t exact = (int64_t)value + (int64_t)offset;
    uint32_t output = UINT32_C(0xA5A5A5A5);
    const int expected_ok = exact >= 0 && (uint64_t)exact <= UINT32_MAX;
    const bool actual_ok = nomenza_twos_to_offset_i32(value, offset, &output);

    if (actual_ok != (expected_ok != 0)) return 0;
    if (expected_ok) return output == (uint32_t)exact;
    return output == UINT32_C(0xA5A5A5A5);
}

static int check_decode(uint32_t code, uint32_t offset)
{
    const int64_t exact = (int64_t)code - (int64_t)offset;
    int32_t output = INT32_C(0x12345678);
    const int expected_ok = exact >= INT32_MIN && exact <= INT32_MAX;
    const bool actual_ok = nomenza_offset_to_twos_i32(code, offset, &output);

    if (actual_ok != (expected_ok != 0)) return 0;
    if (expected_ok) return output == (int32_t)exact;
    return output == INT32_C(0x12345678);
}

int main(void)
{
    static const int32_t signed_edges[] = {
        INT32_MIN, INT32_MIN + 1, -1, 0, 1, INT32_MAX - 1, INT32_MAX
    };
    static const uint32_t unsigned_edges[] = {
        0u, 1u, UINT32_C(0x7FFFFFFF), UINT32_C(0x80000000),
        UINT32_C(0x80000001), UINT32_MAX
    };
    const uint32_t midpoint = UINT32_C(0x80000000);
    uint32_t i;
    uint32_t preserved_code = 7u;
    int32_t preserved_binary = -7;
    size_t j;

    for (j = 0; j < sizeof(signed_edges) / sizeof(signed_edges[0]); ++j) {
        CHECK(check_encode(signed_edges[j], midpoint));
    }
    for (j = 0; j < sizeof(unsigned_edges) / sizeof(unsigned_edges[0]); ++j) {
        CHECK(check_decode(unsigned_edges[j], midpoint));
    }
    CHECK(!nomenza_twos_to_offset_i32(INT32_MIN, 0u, &preserved_code));
    CHECK(preserved_code == 7u);
    CHECK(!nomenza_offset_to_twos_i32(UINT32_MAX, 0u, &preserved_binary));
    CHECK(preserved_binary == -7);
    CHECK(!nomenza_twos_to_offset_i32(0, 0u, NULL));
    CHECK(!nomenza_offset_to_twos_i32(0u, 0u, NULL));

    for (i = 0; i < UINT32_C(100000); ++i) {
        const int32_t value = u32_as_i32(next_u32());
        const uint32_t offset = next_u32();
        const uint32_t code = next_u32();
        CHECK(check_encode(value, offset));
        CHECK(check_decode(code, offset));
    }

    puts("PASS 100,000 deterministic pairs plus boundary and error checks");
    return 0;
}

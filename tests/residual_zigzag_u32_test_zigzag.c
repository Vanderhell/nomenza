#include <nomenza/residual_zigzag_u32.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #x); return 1; } } while (0)

static uint32_t rng_state = UINT32_C(0x950d7a31);

static uint32_t next_u32(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

static int32_t next_i32(void)
{
    const uint32_t bits = next_u32();
    if (bits <= (uint32_t)INT32_MAX) return (int32_t)bits;
    return (int32_t)(-(int64_t)(UINT32_MAX - bits + 1u));
}

static uint32_t reference_encode(int32_t value)
{
    if (value >= 0) return (uint32_t)((uint64_t)(uint32_t)value * 2u);
    return (uint32_t)((uint64_t)(-(int64_t)value) * 2u - 1u);
}

static int32_t reference_decode(uint32_t code)
{
    const int64_t magnitude = (int64_t)(code >> 1);
    return (int32_t)((code & 1u) != 0u ? -magnitude - 1 : magnitude);
}

int main(void)
{
    int32_t value;
    uint32_t iteration;
    for (value = INT16_MIN; value <= INT16_MAX; ++value) {
        const uint32_t code = nomenza_residual_zigzag_u32(value);
        CHECK(code == reference_encode(value));
        CHECK(reference_decode(code) == value);
    }
    CHECK(nomenza_residual_zigzag_u32(0) == 0u);
    CHECK(nomenza_residual_zigzag_u32(-1) == 1u);
    CHECK(nomenza_residual_zigzag_u32(1) == 2u);
    CHECK(nomenza_residual_zigzag_u32(INT32_MAX) == UINT32_MAX - 1u);
    CHECK(nomenza_residual_zigzag_u32(INT32_MIN) == UINT32_MAX);
    for (iteration = 0u; iteration < 100000u; ++iteration) {
        value = next_i32();
        {
            const uint32_t code = nomenza_residual_zigzag_u32(value);
            CHECK(code == reference_encode(value));
            CHECK(reference_decode(code) == value);
        }
    }
    for (iteration = 0u; iteration < 100000u; ++iteration) {
        const uint32_t code = next_u32();
        const int32_t decoded = reference_decode(code);
        CHECK(nomenza_residual_zigzag_u32(decoded) == code);
    }
    return 0;
}

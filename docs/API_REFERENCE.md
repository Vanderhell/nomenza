# Nomenza API reference

Nomenza exposes 21 public C99 functions in four functional groups. Headers are self-contained in `include/nomenza/` and declare functions with C linkage when included from C++. The CMake target is `Nomenza::Nomenza`.

The declarations below are the public signatures. Unless a header explicitly states a failure-side effect, callers should treat output and input buffers as distinct and must not rely on their contents after a failed call. Boolean functions report success with `true`; they do not imply a specific error code.

## Decimal conversion and editing

| API and declaration | Purpose and contract | Header |
|---|---|---|
| `bool nomenza_ascii_pair_to_bcd_u32(const char ascii_pair[2], uint32_t *packed_bcd);` | Converts two ASCII digits to BCD in the low byte. | [header](../include/nomenza/ascii_pair_to_bcd_u32.h) |
| `bool nomenza_decimal_digit_extract_u32(uint32_t value, uint8_t index, uint8_t *digit);` | Extracts units-based decimal index 0–9; leading zeroes are included. Invalid index or null output fails without changing output. | [header](../include/nomenza/decimal_digit_extract_u32.h) |
| `bool nomenza_decimal_insert_digit_u32(uint32_t value, uint8_t index, uint8_t digit, uint32_t *result);` | Inserts a decimal digit at units-indexed gap 0 through the current digit count; invalid/overflow input fails transactionally. | [header](../include/nomenza/decimal_insert_digit_u32.h) |
| `bool nomenza_decimal_remove_digit_u32(uint32_t value, uint8_t index, uint32_t *result);` | Removes a units-indexed decimal digit; invalid position or null result fails without writing. | [header](../include/nomenza/decimal_remove_digit_u32.h) |
| `bool nomenza_decimal_replace_digit_u32(uint32_t value, uint8_t index, uint8_t digit, uint32_t *result);` | Replaces units-indexed position 0–9; invalid/overflow input fails transactionally. | [header](../include/nomenza/decimal_replace_digit_u32.h) |
| `uint8_t nomenza_digit_count_u32(uint32_t value);` | Returns the number of decimal digits; zero has one digit. | [header](../include/nomenza/digit_count_u32.h) |

## Radix encoding

| API and declaration | Purpose | Header |
|---|---|---|
| `bool nomenza_base_n_pack_u32(const uint32_t *digits, size_t count, uint32_t base, uint32_t *packed);` | Packs caller-owned base-N digits into `uint32_t`; invalid or unrepresentable inputs fail. | [header](../include/nomenza/base_n_pack_u32.h) |
| `bool nomenza_base_n_unpack_u32(uint32_t packed, uint32_t base, uint32_t *digits, size_t capacity, size_t *digit_count);` | Unpacks into caller-owned storage and reports the digit count; invalid parameters or insufficient capacity fail. | [header](../include/nomenza/base_n_unpack_u32.h) |
| `bool nomenza_mixed_radix_encode_u32(const uint32_t *digits, const uint32_t *radices, size_t count, uint32_t *value);` | Encodes digits using a caller-provided radix per position; invalid or unrepresentable input fails. | [header](../include/nomenza/mixed_radix_encode_u32.h) |
| `bool nomenza_mixed_radix_decode_u32(uint32_t value, const uint32_t *radices, size_t count, uint32_t *digits, size_t capacity);` | Decodes with per-position radices into caller-owned storage; invalid parameters or insufficient capacity fail. | [header](../include/nomenza/mixed_radix_decode_u32.h) |

## Signed integer representations

| API and declaration | Purpose | Header |
|---|---|---|
| `bool nomenza_sign_magnitude_encode_i32(int32_t value, uint32_t *encoded);` | Encodes an `int32_t` as a 32-bit sign-magnitude word. | [header](../include/nomenza/sign_magnitude_encode_i32.h) |
| `bool nomenza_sign_magnitude_decode_i32(uint32_t encoded, int32_t *value);` | Decodes a sign-magnitude word; the boolean result indicates accepted representation. | [header](../include/nomenza/sign_magnitude_decode_i32.h) |
| `bool nomenza_ones_complement_encode_i32(int32_t value, uint32_t *encoded);` | Encodes an `int32_t` as a 32-bit one's-complement word. | [header](../include/nomenza/ones_complement_encode_i32.h) |
| `bool nomenza_ones_complement_decode_i32(uint32_t encoded, int32_t *value);` | Decodes a one's-complement word; the boolean result indicates accepted representation. | [header](../include/nomenza/ones_complement_decode_i32.h) |
| `int32_t nomenza_signed_unfold_i32(uint32_t code);` | Maps an unsigned 32-bit code to its signed unfolded value. | [header](../include/nomenza/signed_unfold_i32.h) |
| `uint32_t nomenza_residual_zigzag_u32(int32_t residual);` | Maps a signed residual to an unsigned zigzag code. | [header](../include/nomenza/residual_zigzag_u32.h) |
| `bool nomenza_twos_to_offset_i32(int32_t value, uint32_t offset, uint32_t *code);` | Computes `offset + value` when representable in `uint32_t`; otherwise returns false without modifying `*code`. [Direct test](../tests/twos_offset_roundtrip_test.c) | [header](../include/nomenza/twos_to_offset_i32.h) |
| `bool nomenza_offset_to_twos_i32(uint32_t code, uint32_t offset, int32_t *binary);` | Computes `code - offset` when representable in `int32_t`; otherwise returns false without modifying `*binary`. [Direct test](../tests/twos_offset_roundtrip_test.c) | [header](../include/nomenza/offset_to_twos_i32.h) |

## Packed decimal and integer mixing

| API and declaration | Purpose and contract | Header |
|---|---|---|
| `bool nomenza_packed_decimal_validate_u32(uint32_t packed_decimal);` | Validates seven digit nibbles and C, D, or F sign nibble in the documented IBM MQ layout. | [header](../include/nomenza/packed_decimal_validate_u32.h) |
| `bool nomenza_packed_decimal_sign_u32(uint32_t packed_decimal, uint8_t *sign_nibble);` | Returns the raw C, D, or F sign nibble through output storage. | [header](../include/nomenza/packed_decimal_sign_u32.h) |
| `uint32_t nomenza_integer_unmix_u32(uint32_t value);` | Inverts a specific bijective 32-bit mixer modulo 2^32. It is not a cryptographic operation. | [header](../include/nomenza/integer_unmix_u32.h) |

## Examples

```c
#include <nomenza/decimal_digit_extract_u32.h>
#include <stdint.h>
int main(void) {
    uint8_t digit = 0;
    if (!nomenza_decimal_digit_extract_u32(UINT32_C(4207), 2, &digit)) return 1;
    return digit == 2 ? 0 : 2;
}
```

```c
#include <nomenza/base_n_pack_u32.h>
#include <stdint.h>
int main(void) {
    const uint32_t digits[] = { 1, 0, 1, 1 };
    uint32_t packed = 0;
    return nomenza_base_n_pack_u32(digits, 4, 2, &packed) && packed == 11 ? 0 : 1;
}
```

The radix conversion preconditions, exact representation rules, null handling, and output effects are defined by implementation and tests where not explicit in the public header; no stronger guarantee is implied here.

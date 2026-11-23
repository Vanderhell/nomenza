# Nomenza API Reference

## Scope and source of truth

This inventory is extracted from the public `include/` headers. It repeats the declaration and adjacent header description so consumers can locate each primitive. This generated reference does **not** invent range, rounding, aliasing, or failure guarantees absent from the header. A missing contract detail is a review item, not an implied guarantee.

Implemented public declarations in this tree: **19**. Candidate source packages assigned: **26**; candidate count is not API count.

An included declaration without a matching implementation in this project is not counted as an implemented public API. Such declarations are listed separately as dependencies or ownership gaps below.

## Declarations

### `pc_ascii_pair_to_bcd_u32`

- Header: `include/pc_ascii_pair_to_bcd_u32.h`
- Declaration: `bool pc_ascii_pair_to_bcd_u32(const char ascii_pair[2], uint32_t *packed_bcd);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2030_ascii-pair-to-bcd-u32_pc_ascii_pair_to_bcd_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_base_n_pack_u32`

- Header: `include/pc_base_n_pack_u32.h`
- Declaration: `bool pc_base_n_pack_u32(const uint32_t *digits, size_t count, uint32_t base, uint32_t *packed);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0113_base-n-pack-u32_pc_base_n_pack_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_base_n_unpack_u32`

- Header: `include/pc_base_n_unpack_u32.h`
- Declaration: `bool pc_base_n_unpack_u32(uint32_t packed, uint32_t base, uint32_t *digits, size_t capacity, size_t *digit_count);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0114_base-n-unpack-u32_pc_base_n_unpack_u32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_decimal_digit_extract_u32`

- Header: `include/pc_decimal_digit_extract_u32.h`
- Declaration: `bool pc_decimal_digit_extract_u32(uint32_t value,uint8_t index,uint8_t *digit);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/1987_decimal-digit-extract-u32_pc_decimal_digit_extract_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_decimal_insert_digit_u32`

- Header: `include/pc_decimal_insert_digit_u32.h`
- Declaration: `bool pc_decimal_insert_digit_u32(uint32_t value,uint8_t index,uint8_t digit,uint32_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2008_decimal-insert-digit-u32_pc_decimal_insert_digit_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_decimal_remove_digit_u32`

- Header: `include/pc_decimal_remove_digit_u32.h`
- Declaration: `bool pc_decimal_remove_digit_u32(uint32_t value,uint8_t index,uint32_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2009_decimal-remove-digit-u32_pc_decimal_remove_digit_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_decimal_replace_digit_u32`

- Header: `include/pc_decimal_replace_digit_u32.h`
- Declaration: `bool pc_decimal_replace_digit_u32(uint32_t value,uint8_t index,uint8_t digit,uint32_t *result);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2007_decimal-replace-digit-u32_pc_decimal_replace_digit_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_digit_count_u32`

- Header: `include/pc_digit_count_u32.h`
- Declaration: `uint8_t pc_digit_count_u32(uint32_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0616_digit-count-u32_pc_digit_count_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_integer_unmix_u32`

- Header: `include/pc_integer_unmix_u32.h`
- Declaration: `uint32_t pc_integer_unmix_u32(uint32_t value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0619_integer-unmix-u32_pc_integer_unmix_u32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mixed_radix_decode_u32`

- Header: `include/pc_mixed_radix_decode_u32.h`
- Declaration: `bool pc_mixed_radix_decode_u32(uint32_t value, const uint32_t *radices, size_t count, uint32_t *digits, size_t capacity);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0117_mixed-radix-decode-u32_pc_mixed_radix_decode_u32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_mixed_radix_encode_u32`

- Header: `include/pc_mixed_radix_encode_u32.h`
- Declaration: `bool pc_mixed_radix_encode_u32(const uint32_t *digits, const uint32_t *radices, size_t count, uint32_t *value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0116_mixed-radix-encode-u32_pc_mixed_radix_encode_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ones_complement_decode_i32`

- Header: `include/pc_ones_complement_decode_i32.h`
- Declaration: `bool pc_ones_complement_decode_i32(uint32_t encoded, int32_t *value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0108_ones-complement-decode-i32_pc_ones_complement_decode_i32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_ones_complement_encode_i32`

- Header: `include/pc_ones_complement_encode_i32.h`
- Declaration: `bool pc_ones_complement_encode_i32(int32_t value, uint32_t *encoded);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0107_ones-complement-encode-i32_pc_ones_complement_encode_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_packed_decimal_sign_u32`

- Header: `include/pc_packed_decimal_sign_u32.h`
- Declaration: `bool pc_packed_decimal_sign_u32(uint32_t packed_decimal, uint8_t *sign_nibble);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2039_packed-decimal-sign-u32_pc_packed_decimal_sign_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_packed_decimal_validate_u32`

- Header: `include/pc_packed_decimal_validate_u32.h`
- Declaration: `bool pc_packed_decimal_validate_u32(uint32_t packed_decimal);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2037_packed-decimal-validate-u32_pc_packed_decimal_validate_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_residual_zigzag_u32`

- Header: `include/pc_residual_zigzag_u32.h`
- Declaration: `uint32_t pc_residual_zigzag_u32(int32_t residual);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0950_residual-zigzag-u32_pc_residual_zigzag_u32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sign_magnitude_decode_i32`

- Header: `include/pc_sign_magnitude_decode_i32.h`
- Declaration: `bool pc_sign_magnitude_decode_i32(uint32_t encoded, int32_t *value);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0106_sign-magnitude-decode-i32_pc_sign_magnitude_decode_i32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_sign_magnitude_encode_i32`

- Header: `include/pc_sign_magnitude_encode_i32.h`
- Declaration: `bool pc_sign_magnitude_encode_i32(int32_t value, uint32_t *encoded);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/0105_sign-magnitude-encode-i32_pc_sign_magnitude_encode_i32.c`
- Test inventory: The root test-source scan found a direct call in a CTest-wired source. Review that test's assertions and oracle before relying on it.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

### `pc_signed_unfold_i32`

- Header: `include/pc_signed_unfold_i32.h`
- Declaration: `int32_t pc_signed_unfold_i32(uint32_t code);`
- Header description: No adjacent API description found.
- Valid ranges, rounding, failure and aliasing behavior: consult the complete header and implementation; any behavior not explicitly specified remains undocumented and needs review.
- Implementation: `src/2150_signed-unfold-i32_pc_signed_unfold_i32.c`
- Test inventory: A direct call occurs in a preserved module test source; registration is conditional on module source availability and the test not requiring optional __int128.
- Per-API hardware result: NOT VERIFIED by the historical project-level marker; no API-isolated hardware check is recorded.

## Declarations not implemented in this project

These headers are retained as dependency or provenance artifacts. They are not counted as this project's callable API until a corresponding implementation is included and linked.

- `pc_bcd_validate_u32` — `include/pc_bcd_validate_u32.h`; no definition found under this project's `src/`.

- `pc_decimal_digit_count_u64` — `include/roundmath/pc_decimal_digit_count_u64.h`; no definition found under this project's `src/`.

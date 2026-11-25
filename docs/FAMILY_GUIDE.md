# Nomenza functional guide

Nomenza contains deterministic numeric representation and conversion routines for compact embedded and systems code. Public functions are grouped by the operation they perform; every function is independently declared under `include/nomenza/` and implemented in its own translation unit.

## Decimal conversion and editing

ASCII digit conversion, decimal digit extraction, insertion, removal, replacement, and digit counting operate on unsigned 32-bit values. Indexes are units-based where applicable. Some edits can fail when the resulting number cannot fit in `uint32_t`.

## Radix encoding

Base-N packing and unpacking operate on caller-owned digit arrays. Mixed-radix conversion uses a caller-supplied radix for each position. The caller owns storage and must provide capacities and valid radix/digit values; invalid or unrepresentable combinations are reported by the boolean result.

## Signed representations

Sign-magnitude and one's-complement routines translate explicit 32-bit encodings. Zigzag residual mapping and signed unfolding provide alternative integer mappings. These encodings are not interchangeable; select the representation required by the surrounding data format.

## Packed decimal and mixing

Packed-decimal validation and sign extraction support the documented IBM MQ packed-decimal layout. Integer unmix reverses a specific bijective 32-bit mixer; it is not a general-purpose hash reversal API.

See [API Reference](API_REFERENCE.md) for the public names and headers. Inputs and outputs remain caller-owned; the library does not require an operating system or dynamic allocation.

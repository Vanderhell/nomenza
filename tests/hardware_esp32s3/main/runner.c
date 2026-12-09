#ifdef HW_PROFILE_MODE
void hw_trace_dump(void);
#endif
#include <stdio.h>
#include <stddef.h>
typedef int (*hw_test_fn)(void);
typedef struct { const char *name; hw_test_fn run; } hw_test_case;
int hw_test_0(void);
static int invoke_0(void) { return hw_test_0(); }
int hw_test_1(void);
static int invoke_1(void) { return hw_test_1(); }
int hw_test_2(void);
static int invoke_2(void) { return hw_test_2(); }
int hw_test_3(void);
static int invoke_3(void) { return hw_test_3(); }
int hw_test_4(void);
static int invoke_4(void) { return hw_test_4(); }
int hw_test_5(void);
static int invoke_5(void) { return hw_test_5(); }
int hw_test_6(void);
static int invoke_6(void) { return hw_test_6(); }
int hw_test_7(void);
static int invoke_7(void) { return hw_test_7(); }
int hw_test_8(void);
static int invoke_8(void) { return hw_test_8(); }
int hw_test_9(void);
static int invoke_9(void) { return hw_test_9(); }
int hw_test_10(void);
static int invoke_10(void) { return hw_test_10(); }
int hw_test_11(void);
static int invoke_11(void) { return hw_test_11(); }
int hw_test_12(void);
static int invoke_12(void) { return hw_test_12(); }
int hw_test_13(void);
static int invoke_13(void) { return hw_test_13(); }
int hw_test_14(void);
static int invoke_14(void) { return hw_test_14(); }
int hw_test_15(void);
static int invoke_15(void) { return hw_test_15(); }
int hw_test_16(void);
static int invoke_16(void) { return hw_test_16(); }
int hw_test_17(void);
static int invoke_17(void) { return hw_test_17(); }
int hw_test_18(void);
static int invoke_18(void) { return hw_test_18(); }
int hw_test_19(void);
static int invoke_19(void) { return hw_test_19(); }
int hw_test_20(void);
static int invoke_20(void) { return hw_test_20(); }
int hw_test_21(void);
static int invoke_21(void) { return hw_test_21(); }
int hw_test_22(void);
static int invoke_22(void) { return hw_test_22(); }
int hw_test_23(void);
static int invoke_23(void) { return hw_test_23(); }
int hw_test_24(void);
static int invoke_24(void) { return hw_test_24(); }
int hw_test_25(void);
static int invoke_25(void) { return hw_test_25(); }
int hw_test_26(void);
static int invoke_26(void) { return hw_test_26(); }
int hw_test_27(void);
static int invoke_27(void) { return hw_test_27(); }
int hw_test_28(void);
static int invoke_28(void) { return hw_test_28(); }
int hw_test_29(void);
static int invoke_29(void) { return hw_test_29(); }
int hw_test_30(void);
static int invoke_30(void) { return hw_test_30(); }
int hw_test_31(void);
static int invoke_31(void) { return hw_test_31(); }
int hw_test_32(void);
static int invoke_32(void) { return hw_test_32(); }
int hw_test_33(void);
static int invoke_33(void) { return hw_test_33(); }
static const hw_test_case tests[] = {
  { "ascii_pair_to_bcd_u32_test_c", invoke_0 },
  { "base_n_pack_u32_test_basic", invoke_1 },
  { "decimal_digit_extract_u32_test_c", invoke_2 },
  { "decimal_insert_digit_u32_test_c", invoke_3 },
  { "decimal_remove_digit_u32_test_c", invoke_4 },
  { "decimal_replace_digit_u32_test_c", invoke_5 },
  { "digit_count_u32_experiment", invoke_6 },
  { "missing_api_coverage", invoke_7 },
  { "mixed_radix_encode_u32_test_basic", invoke_8 },
  { "ones_complement_encode_i32_test_basic", invoke_9 },
  { "packed_decimal_sign_u32_test_c", invoke_10 },
  { "packed_decimal_validate_u32_test_c", invoke_11 },
  { "residual_zigzag_u32_test_zigzag", invoke_12 },
  { "sign_magnitude_encode_i32_test_basic", invoke_13 },
  { "twos_offset_roundtrip_test", invoke_14 },
  { "test_basic", invoke_15 },
  { "test_basic", invoke_16 },
  { "test_basic", invoke_17 },
  { "test_basic", invoke_18 },
  { "test_basic", invoke_19 },
  { "test_basic", invoke_20 },
  { "test_basic", invoke_21 },
  { "test_basic", invoke_22 },
  { "experiment", invoke_23 },
  { "experiment", invoke_24 },
  { "test_zigzag", invoke_25 },
  { "test_c", invoke_26 },
  { "test_c", invoke_27 },
  { "test_c", invoke_28 },
  { "test_c", invoke_29 },
  { "test_c", invoke_30 },
  { "test_c", invoke_31 },
  { "test_c", invoke_32 },
  { "differential", invoke_33 },
};
void app_main(void) {
  unsigned passed=0u;
  const unsigned total=(unsigned)(sizeof(tests)/sizeof(tests[0]));
  printf("HW_RUNNING|total=%u\n",total);
  for (unsigned i=0u; i<total; ++i) {
    const int rc=tests[i].run();
    if (rc==0) { ++passed; printf("HW_TEST_PASS|index=%u|test=%s\n",i+1u,tests[i].name); }
    else printf("HW_FAIL|index=%u|test=%s|rc=%d\n",i+1u,tests[i].name,rc);
  }
  if (passed==total) printf("NOMENZA_HW_ALL_PASS|passed=%u/%u|first_failed=0\n",passed,total);
  else printf("_HW_FAIL|passed=%u/%u\n",passed,total);
#ifdef HW_PROFILE_MODE
  hw_trace_dump();
#endif
}

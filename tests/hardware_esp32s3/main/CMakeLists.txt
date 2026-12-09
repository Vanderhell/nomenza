set(ROOT "${CMAKE_CURRENT_LIST_DIR}/../../..")
set(HW_TEST_SOURCES
"${ROOT}/tests/ascii_pair_to_bcd_u32_test_c.c"
"${ROOT}/tests/base_n_pack_u32_test_basic.c"
"${ROOT}/tests/decimal_digit_extract_u32_test_c.c"
"${ROOT}/tests/decimal_insert_digit_u32_test_c.c"
"${ROOT}/tests/decimal_remove_digit_u32_test_c.c"
"${ROOT}/tests/decimal_replace_digit_u32_test_c.c"
"${ROOT}/tests/digit_count_u32_experiment.c"
"${ROOT}/tests/missing_api_coverage.c"
"${ROOT}/tests/mixed_radix_encode_u32_test_basic.c"
"${ROOT}/tests/ones_complement_encode_i32_test_basic.c"
"${ROOT}/tests/packed_decimal_sign_u32_test_c.c"
"${ROOT}/tests/packed_decimal_validate_u32_test_c.c"
"${ROOT}/tests/residual_zigzag_u32_test_zigzag.c"
"${ROOT}/tests/sign_magnitude_encode_i32_test_basic.c"
"${ROOT}/tests/twos_offset_roundtrip_test.c"
"${ROOT}/tests/oracle_snapshots/0105_sign-magnitude-encode-i32/tests/test_basic.c"
"${ROOT}/tests/oracle_snapshots/0106_sign-magnitude-decode-i32/tests/test_basic.c"
"${ROOT}/tests/oracle_snapshots/0107_ones-complement-encode-i32/tests/test_basic.c"
"${ROOT}/tests/oracle_snapshots/0108_ones-complement-decode-i32/tests/test_basic.c"
"${ROOT}/tests/oracle_snapshots/0113_base-n-pack-u32/tests/test_basic.c"
"${ROOT}/tests/oracle_snapshots/0114_base-n-unpack-u32/tests/test_basic.c"
"${ROOT}/tests/oracle_snapshots/0116_mixed-radix-encode-u32/tests/test_basic.c"
"${ROOT}/tests/oracle_snapshots/0117_mixed-radix-decode-u32/tests/test_basic.c"
"${ROOT}/tests/oracle_snapshots/0616_digit-count-u32/tests/experiment.c"
"${ROOT}/tests/oracle_snapshots/0619_integer-unmix-u32/tests/experiment.c"
"${ROOT}/tests/oracle_snapshots/0950_residual-zigzag-u32/tests/test_zigzag.c"
"${ROOT}/tests/oracle_snapshots/1987_decimal-digit-extract-u32/tests/test_c.c"
"${ROOT}/tests/oracle_snapshots/2007_decimal-replace-digit-u32/tests/test_c.c"
"${ROOT}/tests/oracle_snapshots/2008_decimal-insert-digit-u32/tests/test_c.c"
"${ROOT}/tests/oracle_snapshots/2009_decimal-remove-digit-u32/tests/test_c.c"
"${ROOT}/tests/oracle_snapshots/2030_ascii-pair-to-bcd-u32/tests/test_c.c"
"${ROOT}/tests/oracle_snapshots/2037_packed-decimal-validate-u32/tests/test_c.c"
"${ROOT}/tests/oracle_snapshots/2039_packed-decimal-sign-u32/tests/test_c.c"
"${ROOT}/tests/oracle_snapshots/2150_signed-unfold-i32/tests/differential.c"
)
set(HW_LIBRARY_SOURCES
"${ROOT}/src/ascii_pair_to_bcd_u32.c"
"${ROOT}/src/base_n_pack_u32.c"
"${ROOT}/src/base_n_unpack_u32.c"
"${ROOT}/src/decimal_digit_extract_u32.c"
"${ROOT}/src/decimal_insert_digit_u32.c"
"${ROOT}/src/decimal_remove_digit_u32.c"
"${ROOT}/src/decimal_replace_digit_u32.c"
"${ROOT}/src/digit_count_u32.c"
"${ROOT}/src/integer_unmix_u32.c"
"${ROOT}/src/mixed_radix_decode_u32.c"
"${ROOT}/src/mixed_radix_encode_u32.c"
"${ROOT}/src/offset_to_twos_i32.c"
"${ROOT}/src/ones_complement_decode_i32.c"
"${ROOT}/src/ones_complement_encode_i32.c"
"${ROOT}/src/packed_decimal_sign_u32.c"
"${ROOT}/src/packed_decimal_validate_u32.c"
"${ROOT}/src/residual_zigzag_u32.c"
"${ROOT}/src/sign_magnitude_decode_i32.c"
"${ROOT}/src/sign_magnitude_encode_i32.c"
"${ROOT}/src/signed_unfold_i32.c"
"${ROOT}/src/twos_to_offset_i32.c"
)
option(HW_PROFILE_MODE "Enable library cycle profiling" OFF)
set(HW_PROFILE_SOURCES)
if(HW_PROFILE_MODE)
  list(APPEND HW_PROFILE_SOURCES "hw_trace.c")
endif()
idf_component_register(SRCS "runner.c" ${HW_PROFILE_SOURCES} ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  INCLUDE_DIRS "${ROOT}/include" "${ROOT}/src" "${ROOT}/tests")
if(HW_PROFILE_MODE)
  set_source_files_properties("runner.c" PROPERTIES COMPILE_DEFINITIONS "HW_PROFILE_MODE")
endif()
set_source_files_properties("runner.c" ${HW_TEST_SOURCES} ${HW_LIBRARY_SOURCES}
  PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG")
if(HW_PROFILE_MODE)
  set_source_files_properties(${HW_LIBRARY_SOURCES}
    PROPERTIES COMPILE_OPTIONS "-std=gnu99;-O3;-UNDEBUG;-finstrument-functions")
endif()
set_source_files_properties("${ROOT}/tests/ascii_pair_to_bcd_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_0)
set_source_files_properties("${ROOT}/tests/base_n_pack_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_1)
set_source_files_properties("${ROOT}/tests/decimal_digit_extract_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_2)
set_source_files_properties("${ROOT}/tests/decimal_insert_digit_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_3)
set_source_files_properties("${ROOT}/tests/decimal_remove_digit_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_4)
set_source_files_properties("${ROOT}/tests/decimal_replace_digit_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_5)
set_source_files_properties("${ROOT}/tests/digit_count_u32_experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_6)
set_source_files_properties("${ROOT}/tests/missing_api_coverage.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_7)
set_source_files_properties("${ROOT}/tests/mixed_radix_encode_u32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_8)
set_source_files_properties("${ROOT}/tests/ones_complement_encode_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_9)
set_source_files_properties("${ROOT}/tests/packed_decimal_sign_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_10)
set_source_files_properties("${ROOT}/tests/packed_decimal_validate_u32_test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_11)
set_source_files_properties("${ROOT}/tests/residual_zigzag_u32_test_zigzag.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_12)
set_source_files_properties("${ROOT}/tests/sign_magnitude_encode_i32_test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_13)
set_source_files_properties("${ROOT}/tests/twos_offset_roundtrip_test.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_14)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0105_sign-magnitude-encode-i32/tests/test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_15)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0106_sign-magnitude-decode-i32/tests/test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_16)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0107_ones-complement-encode-i32/tests/test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_17)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0108_ones-complement-decode-i32/tests/test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_18)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0113_base-n-pack-u32/tests/test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_19)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0114_base-n-unpack-u32/tests/test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_20)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0116_mixed-radix-encode-u32/tests/test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_21)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0117_mixed-radix-decode-u32/tests/test_basic.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_22)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0616_digit-count-u32/tests/experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_23)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0619_integer-unmix-u32/tests/experiment.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_24)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/0950_residual-zigzag-u32/tests/test_zigzag.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_25)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/1987_decimal-digit-extract-u32/tests/test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_26)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/2007_decimal-replace-digit-u32/tests/test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_27)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/2008_decimal-insert-digit-u32/tests/test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_28)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/2009_decimal-remove-digit-u32/tests/test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_29)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/2030_ascii-pair-to-bcd-u32/tests/test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_30)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/2037_packed-decimal-validate-u32/tests/test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_31)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/2039_packed-decimal-sign-u32/tests/test_c.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_32)
set_source_files_properties("${ROOT}/tests/oracle_snapshots/2150_signed-unfold-i32/tests/differential.c" PROPERTIES COMPILE_DEFINITIONS main=hw_test_33)

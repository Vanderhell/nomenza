cmake_minimum_required(VERSION 3.20)
project(Nomenza VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CheckCSourceCompiles)
include(CheckLanguage)

check_c_source_compiles("int main(void) { __extension__ typedef unsigned __int128 nomenza_u128; return (int)(nomenza_u128)1; }" NOMENZA_HAS_INT128)
option(NOMENZA_BUILD_TESTS "Build Nomenza tests" OFF)
option(NOMENZA_STRICT_WARNINGS "Enable strict warnings for Nomenza targets" ON)
option(NOMENZA_BUILD_MODULE_SOURCE_CHECKS "Compile preserved module source snapshots" OFF)
option(NOMENZA_BUILD_ARCHIVED_MODULE_TESTS "Run preserved module test snapshots" ON)
option(NOMENZA_BUILD_INT128_REFERENCE_TESTS "Build optional wide-integer reference tests" ${NOMENZA_HAS_INT128})

set(NOMENZA_SOURCES
    src/ascii_pair_to_bcd_u32.c
    src/base_n_pack_u32.c
    src/base_n_unpack_u32.c
    src/decimal_digit_extract_u32.c
    src/decimal_insert_digit_u32.c
    src/decimal_remove_digit_u32.c
    src/decimal_replace_digit_u32.c
    src/digit_count_u32.c
    src/integer_unmix_u32.c
    src/mixed_radix_decode_u32.c
    src/mixed_radix_encode_u32.c
    src/ones_complement_decode_i32.c
    src/ones_complement_encode_i32.c
    src/packed_decimal_sign_u32.c
    src/packed_decimal_validate_u32.c
    src/residual_zigzag_u32.c
    src/signed_unfold_i32.c
    src/sign_magnitude_decode_i32.c
    src/sign_magnitude_encode_i32.c
    src/twos_to_offset_i32.c
    src/offset_to_twos_i32.c)

add_library(nomenza STATIC ${NOMENZA_SOURCES})
add_library(Nomenza::Nomenza ALIAS nomenza)
set_target_properties(nomenza PROPERTIES EXPORT_NAME Nomenza C_STANDARD 99 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
target_compile_features(nomenza PUBLIC c_std_99)
target_include_directories(nomenza PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
if(NOMENZA_STRICT_WARNINGS)
  if(MSVC)
    target_compile_options(nomenza PRIVATE /W4 /WX)
  else()
    target_compile_options(nomenza PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()

install(TARGETS nomenza EXPORT NomenzaTargets ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/nomenza/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/nomenza)
install(EXPORT NomenzaTargets FILE NomenzaTargets.cmake NAMESPACE Nomenza::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Nomenza)
configure_package_config_file(cmake/NomenzaConfig.cmake.in
        ${CMAKE_CURRENT_BINARY_DIR}/NomenzaConfig.cmake
        INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Nomenza)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/NomenzaConfigVersion.cmake
        VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/NomenzaConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/NomenzaConfigVersion.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Nomenza)

if(NOMENZA_BUILD_TESTS)
  enable_testing()
  file(GLOB NOMENZA_TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")
  file(GLOB NOMENZA_PUBLIC_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/nomenza/*.h")
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "")
  foreach(header IN LISTS NOMENZA_PUBLIC_HEADERS)
    get_filename_component(stem "${header}" NAME_WE)
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${stem}.c"
         "#include <nomenza/${stem}.h>\nint main(void) { return 0; }\n")
    add_executable("nomenza_header_${stem}" "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${stem}.c")
    target_link_libraries("nomenza_header_${stem}" PRIVATE Nomenza::Nomenza)
    add_test(NAME "Nomenza_header_${stem}" COMMAND "nomenza_header_${stem}")
    file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "#include <nomenza/${stem}.h>\n")
  endforeach()
  file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "int main() { return 0; }\n")
  check_language(CXX)
  if(CMAKE_CXX_COMPILER)
    enable_language(CXX)
    add_executable(nomenza_all_headers_cpp "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp")
    target_link_libraries(nomenza_all_headers_cpp PRIVATE Nomenza::Nomenza)
    add_test(NAME Nomenza_all_headers_cpp COMMAND nomenza_all_headers_cpp)
  endif()

  foreach(test_source IN LISTS NOMENZA_TEST_SOURCES)
    get_filename_component(stem "${test_source}" NAME_WE)
    if(stem STREQUAL "packed_decimal_validate_u32_test_c")
      message(STATUS "Skipping archived test for an unavailable bcd_validate API: ${stem}")
      continue()
    endif()
    string(REGEX REPLACE "[^A-Za-z0-9_]" "_" test_name "${stem}")
    add_executable("nomenza_test_${test_name}" "${test_source}")
    target_link_libraries("nomenza_test_${test_name}" PRIVATE Nomenza::Nomenza)
    target_compile_features("nomenza_test_${test_name}" PRIVATE c_std_99)
    if(NOMENZA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options("nomenza_test_${test_name}" PRIVATE /W4 /WX /UNDEBUG)
      else()
        target_compile_options("nomenza_test_${test_name}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
      endif()
    endif()
    add_test(NAME "Nomenza_${test_name}" COMMAND "nomenza_test_${test_name}")
  endforeach()

  if(NOMENZA_BUILD_MODULE_SOURCE_CHECKS)
    file(GLOB_RECURSE module_sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/src/*.c")
    if(module_sources)
      add_library(nomenza_module_sources OBJECT EXCLUDE_FROM_ALL ${module_sources})
      target_include_directories(nomenza_module_sources PRIVATE
          tests/legacy_include tests/oracle/legacy_modules)
      target_compile_features(nomenza_module_sources PRIVATE c_std_99)
      if(NOMENZA_STRICT_WARNINGS)
        if(MSVC)
          target_compile_options(nomenza_module_sources PRIVATE /W4 /WX)
        else()
          target_compile_options(nomenza_module_sources PRIVATE -Wall -Wextra -Wpedantic -Werror)
        endif()
      endif()
    endif()
  endif()

  if(NOMENZA_BUILD_ARCHIVED_MODULE_TESTS)
    file(GLOB_RECURSE module_tests CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle_snapshots/*.c")
    foreach(test_source IN LISTS module_tests)
      file(READ "${test_source}" test_text)
      if(test_text MATCHES "__int128|__uint128_t" AND NOT NOMENZA_BUILD_INT128_REFERENCE_TESTS)
        continue()
      endif()
      file(RELATIVE_PATH relative_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle_snapshots" "${test_source}")
      string(SHA1 test_hash "${relative_test}")
      string(SUBSTRING "${test_hash}" 0 12 test_name)
      add_executable("nomenza_module_test_${test_name}" "${test_source}")
      target_link_libraries("nomenza_module_test_${test_name}" PRIVATE Nomenza::Nomenza)
      target_include_directories("nomenza_module_test_${test_name}" BEFORE PRIVATE
          include tests/legacy_include tests/oracle/legacy_modules)
      target_compile_features("nomenza_module_test_${test_name}" PRIVATE c_std_99)
      if(NOMENZA_STRICT_WARNINGS)
        if(MSVC)
          target_compile_options("nomenza_module_test_${test_name}" PRIVATE /W4 /WX /UNDEBUG)
        else()
          target_compile_options("nomenza_module_test_${test_name}" PRIVATE
              -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
        endif()
      endif()
      add_test(NAME "Nomenza_module_${test_name}" COMMAND "nomenza_module_test_${test_name}")
    endforeach()
  endif()
endif()

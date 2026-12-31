cmake_minimum_required(VERSION 3.28)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "Use an out-of-source build: cmake --preset debug")
endif()

project(target_tracker LANGUAGES CXX)

include(CTest)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(TARGET_TRACKER_WARNINGS_AS_ERRORS "Treat warnings in project-owned code as errors" OFF)
option(TARGET_TRACKER_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(TARGET_TRACKER_ENABLE_COVERAGE "Enable GCC coverage instrumentation" OFF)

if(TARGET_TRACKER_ENABLE_SANITIZERS AND TARGET_TRACKER_ENABLE_COVERAGE)
    message(FATAL_ERROR "Use separate sanitizer and coverage build directories")
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 14)
    message(FATAL_ERROR "The initial GNU toolchain baseline is GCC 14")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 18)
    message(FATAL_ERROR "The initial Clang toolchain baseline is Clang 18")
endif()

# Keep project-owned compile/link policy on targets, not global flags.
add_library(target_tracker_project_options INTERFACE)
target_compile_features(target_tracker_project_options INTERFACE cxx_std_23)

if(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    target_compile_options(target_tracker_project_options INTERFACE
        -Wall -Wextra -Wpedantic
        $<$<BOOL:${TARGET_TRACKER_WARNINGS_AS_ERRORS}>:-Werror>)
endif()

if(TARGET_TRACKER_ENABLE_SANITIZERS)
    if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux" OR NOT CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang)$")
        message(FATAL_ERROR "The initial sanitizer configuration supports Linux GCC/Clang")
    endif()
    target_compile_options(target_tracker_project_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
    target_link_options(target_tracker_project_options INTERFACE
        -fsanitize=address,undefined -fno-sanitize-recover=all)
endif()

if(TARGET_TRACKER_ENABLE_COVERAGE)
    if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        message(FATAL_ERROR "The initial coverage configuration requires GCC and matching gcov")
    endif()
    target_compile_options(target_tracker_project_options INTERFACE --coverage)
    target_link_options(target_tracker_project_options INTERFACE --coverage)
endif()

# Always compile the separate probe so even BUILD_TESTING=OFF checks the language/library contract.
add_executable(target_tracker_toolchain_probe cmake/toolchain_probe.cpp)
target_link_libraries(target_tracker_toolchain_probe PRIVATE target_tracker_project_options)
set_target_properties(target_tracker_toolchain_probe PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO)

find_package(PROJ 9 CONFIG REQUIRED)
add_library(geotracker STATIC src/geographic_coordinate.cpp src/look_angle.cpp src/gps_tracker.cpp)
target_link_libraries(geotracker PRIVATE PROJ::proj)
add_library(geotracker::geotracker ALIAS geotracker)
target_include_directories(geotracker PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_compile_features(geotracker PUBLIC cxx_std_23)
target_link_libraries(geotracker PRIVATE $<BUILD_INTERFACE:target_tracker_project_options>)
set_target_properties(geotracker PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO)

# Share the application-only parser without exporting CLI implementation.
add_library(geotracker_record_parser STATIC apps/record_parser.cpp)
target_link_libraries(geotracker_record_parser PRIVATE
    geotracker::geotracker target_tracker_project_options)
set_target_properties(geotracker_record_parser PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO)

add_executable(geotracker_validate apps/geotracker_validate.cpp)
target_link_libraries(geotracker_validate PRIVATE
    geotracker_record_parser geotracker::geotracker target_tracker_project_options)
set_target_properties(geotracker_validate PROPERTIES
    OUTPUT_NAME geotracker-validate
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO)

add_executable(target_tracker_cli apps/target_tracker.cpp apps/live.cpp)
target_link_libraries(target_tracker_cli PRIVATE
    geotracker_record_parser geotracker::geotracker target_tracker_project_options)
set_target_properties(target_tracker_cli PROPERTIES
    OUTPUT_NAME target-tracker
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO)

add_executable(look_angle_calculator apps/look_angle_calculator.cpp)
target_link_libraries(look_angle_calculator PRIVATE
    geotracker_record_parser geotracker::geotracker target_tracker_project_options)
set_target_properties(look_angle_calculator PROPERTIES OUTPUT_NAME look-angle-calculator CXX_EXTENSIONS NO)

# Instrumented artifacts are for verification, not installation.
if(NOT TARGET_TRACKER_ENABLE_SANITIZERS AND NOT TARGET_TRACKER_ENABLE_COVERAGE)
    set(package_dir "${CMAKE_INSTALL_LIBDIR}/cmake/geotracker")
    configure_package_config_file(
        cmake/geotrackerConfig.cmake.in
        "${CMAKE_CURRENT_BINARY_DIR}/geotrackerConfig.cmake"
        INSTALL_DESTINATION "${package_dir}")

    install(TARGETS geotracker EXPORT geotrackerTargets
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")
    install(TARGETS geotracker_validate target_tracker_cli look_angle_calculator
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}")
    install(DIRECTORY include/geotracker
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
    install(EXPORT geotrackerTargets
        NAMESPACE geotracker::
        DESTINATION "${package_dir}")
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/geotrackerConfig.cmake"
        DESTINATION "${package_dir}")
endif()

if(BUILD_TESTING)
    add_executable(gps_tracker_tests tests/gps_tracker_tests.cpp)
    target_link_libraries(gps_tracker_tests PRIVATE geotracker::geotracker target_tracker_project_options)
    set_target_properties(gps_tracker_tests PROPERTIES CXX_EXTENSIONS NO)
    add_test(NAME gps_tracker_contract COMMAND gps_tracker_tests)
    add_test(NAME gps_live_cli COMMAND bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/live_cli.sh
        $<TARGET_FILE:target_tracker_cli>)
    set_tests_properties(gps_live_cli PROPERTIES TIMEOUT 60)

    add_executable(look_angle_tests tests/look_angle_tests.cpp)
    target_link_libraries(look_angle_tests PRIVATE geotracker::geotracker target_tracker_project_options)
    set_target_properties(look_angle_tests PROPERTIES CXX_EXTENSIONS NO)
    add_test(NAME look_angle_reference COMMAND look_angle_tests)
    add_test(NAME look_angle_cli COMMAND bash ${CMAKE_CURRENT_SOURCE_DIR}/tests/look_angle_cli.sh
        $<TARGET_FILE:look_angle_calculator>)
    set_tests_properties(look_angle_cli PROPERTIES TIMEOUT 60)
    add_test(NAME toolchain_contract COMMAND target_tracker_toolchain_probe)

    # This target only compiles; it checks the public header and consumer contract.
    add_library(geotracker_public_header_check OBJECT tests/public_header_check.cpp)
    target_link_libraries(geotracker_public_header_check PRIVATE
        geotracker::geotracker target_tracker_project_options)
    set_target_properties(geotracker_public_header_check PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO)

    add_executable(geotracker_value_tests tests/geographic_coordinate_tests.cpp)
    target_link_libraries(geotracker_value_tests PRIVATE
        geotracker::geotracker target_tracker_project_options)
    set_target_properties(geotracker_value_tests PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO)
    add_test(NAME geographic_coordinate_contract COMMAND geotracker_value_tests)
    add_executable(geotracker_record_reader_tests tests/record_reader_tests.cpp)
    target_link_libraries(geotracker_record_reader_tests PRIVATE
        geotracker_record_parser geotracker::geotracker target_tracker_project_options)
    set_target_properties(geotracker_record_reader_tests PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO)
    add_test(NAME bounded_record_reader_contract COMMAND geotracker_record_reader_tests)
    add_test(NAME offline_validator_contract COMMAND
        ${CMAKE_COMMAND}
        -DVALIDATOR=$<TARGET_FILE:geotracker_validate>
        -DTEST_WORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/validator-test-data
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/validate_cli.cmake)
    add_test(NAME offline_archive_contract COMMAND
        ${CMAKE_COMMAND}
        -DARCHIVE_TOOL=$<TARGET_FILE:target_tracker_cli>
        -DTEST_WORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/archive-test-data
        -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/archive_cli.cmake)
    set_tests_properties(offline_validator_contract offline_archive_contract PROPERTIES TIMEOUT 60)
endif()

message(STATUS "Building the PROJ-backed survey library and offline utilities")

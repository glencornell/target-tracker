cmake_minimum_required(VERSION 3.28)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "Use an out-of-source build: cmake --preset debug")
endif()

project(target_tracker LANGUAGES CXX)

include(CTest)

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

# Phase A deliberately has no migrated production library or application yet.
# Always compile the probe so even BUILD_TESTING=OFF checks the language/library contract.
add_executable(target_tracker_toolchain_probe cmake/toolchain_probe.cpp)
target_link_libraries(target_tracker_toolchain_probe PRIVATE target_tracker_project_options)
set_target_properties(target_tracker_toolchain_probe PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO)

if(BUILD_TESTING)
    add_test(NAME toolchain_contract COMMAND target_tracker_toolchain_probe)
endif()

message(STATUS "Phase A: building the C++23 toolchain probe only; legacy code is not part of this build")

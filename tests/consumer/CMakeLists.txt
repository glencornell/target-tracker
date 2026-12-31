cmake_minimum_required(VERSION 3.28)
project(geotracker_consumer LANGUAGES CXX)

if(NOT DEFINED GEOTRACKER_TEST_PREFIX)
    message(FATAL_ERROR "Set GEOTRACKER_TEST_PREFIX to the staged installation")
endif()
find_package(geotracker CONFIG REQUIRED PATHS "${GEOTRACKER_TEST_PREFIX}" NO_DEFAULT_PATH)
add_executable(consumer main.cpp)
target_link_libraries(consumer PRIVATE geotracker::geotracker)
set_target_properties(consumer PROPERTIES CXX_EXTENSIONS NO)

enable_testing()
add_test(NAME installed_consumer COMMAND consumer)

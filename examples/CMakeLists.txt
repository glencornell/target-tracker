cmake_minimum_required(VERSION 3.28)
project(geotracker_example LANGUAGES CXX)

find_package(geotracker CONFIG REQUIRED)
add_executable(coordinate coordinate.cpp)
target_link_libraries(coordinate PRIVATE geotracker::geotracker)
set_target_properties(coordinate PROPERTIES CXX_EXTENSIONS NO)

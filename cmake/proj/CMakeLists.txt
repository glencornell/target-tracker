cmake_minimum_required(VERSION 3.28)
project(geotracker_dependencies LANGUAGES C CXX)
# Keep upstream build options and install rules separate from our package.
set(EXTRACTED_CPM_VERSION 0.42.0)
include(../CPM.cmake)
CPMAddPackage(
    NAME PROJ
    VERSION 9.5.1
    GITHUB_REPOSITORY OSGeo/PROJ
    GIT_TAG 41f79ccfe107d3951dac6826f289b55d17cc3b81
    OPTIONS "BUILD_TESTING OFF" "BUILD_APPS OFF" "BUILD_EXAMPLES OFF"
            "ENABLE_CURL OFF" "ENABLE_TIFF OFF" "BUILD_SHARED_LIBS ON")

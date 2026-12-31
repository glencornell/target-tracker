cmake_minimum_required(VERSION 3.28)

# Report project-owned implementation files individually; no standard-library,
# build probe, or test-harness code contributes to the reported percentages.
if(NOT DEFINED GCOV OR NOT DEFINED BUILD_DIR)
    message(FATAL_ERROR "Set GCOV to the matching gcov executable and BUILD_DIR to the coverage build")
endif()

if(NOT DEFINED MIN_LINE_PERCENT)
    set(MIN_LINE_PERCENT 0)
endif()
if(NOT MIN_LINE_PERCENT MATCHES "^[0-9]+([.][0-9]+)?$" OR MIN_LINE_PERCENT GREATER 100)
    message(FATAL_ERROR "MIN_LINE_PERCENT must be a number from 0 to 100")
endif()

# The explicit enrollment list maps retained implementation sources to their
# instrumented object directories. Check it against the production source tree
# before reading gcov summaries; missing or stale enrollment is a CI failure.
if(NOT DEFINED SOURCE_DIR)
    get_filename_component(SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
endif()
foreach(directory IN ITEMS src apps)
    if(NOT IS_DIRECTORY "${SOURCE_DIR}/${directory}")
        message(FATAL_ERROR "Coverage source directory not found: ${SOURCE_DIR}/${directory}")
    endif()
endforeach()

set(entries
    "geotracker.dir/src/gps_tracker.cpp"
    "target_tracker_cli.dir/apps/live.cpp"
    "geotracker.dir/src/look_angle.cpp"
    "look_angle_calculator.dir/apps/look_angle_calculator.cpp"
    "geotracker.dir/src/geographic_coordinate.cpp"
    "geotracker_validate.dir/apps/geotracker_validate.cpp"
    "geotracker_record_parser.dir/apps/record_parser.cpp"
    "target_tracker_cli.dir/apps/target_tracker.cpp")

file(GLOB_RECURSE retained_sources LIST_DIRECTORIES FALSE RELATIVE "${SOURCE_DIR}"
    "${SOURCE_DIR}/src/*.cpp" "${SOURCE_DIR}/src/*.cc" "${SOURCE_DIR}/src/*.cxx"
    "${SOURCE_DIR}/apps/*.cpp" "${SOURCE_DIR}/apps/*.cc" "${SOURCE_DIR}/apps/*.cxx")
set(enrolled_sources)
foreach(entry IN LISTS entries)
    if(NOT entry MATCHES "^[^/]+[.]dir/((src|apps)/.+)$")
        message(FATAL_ERROR "Malformed coverage enrollment: ${entry}")
    endif()
    set(source "${CMAKE_MATCH_1}")
    if(source IN_LIST enrolled_sources)
        message(FATAL_ERROR "Duplicate coverage enrollment: ${source}")
    endif()
    if(NOT source IN_LIST retained_sources)
        message(FATAL_ERROR "Stale coverage enrollment: ${source}")
    endif()
    list(APPEND enrolled_sources "${source}")
endforeach()
foreach(source IN LISTS retained_sources)
    if(NOT source IN_LIST enrolled_sources)
        message(FATAL_ERROR "Missing coverage enrollment: ${source}")
    endif()
endforeach()

foreach(entry IN LISTS entries)
    get_filename_component(filename "${entry}" NAME)
    execute_process(
        COMMAND "${GCOV}" -b -c -n "${BUILD_DIR}/CMakeFiles/${entry}.gcno"
        RESULT_VARIABLE result OUTPUT_VARIABLE report ERROR_VARIABLE errors)
    if(NOT "${result}" STREQUAL "0" OR NOT "${errors}" STREQUAL "")
        message(FATAL_ERROR "gcov failed for ${filename}: ${errors}")
    endif()

    # gcov may also report standard-library and public-header inline code.
    # Select the implementation's own summary and fail if it is missing.
    string(REPLACE "\n" ";" lines "${report}")
    set(found FALSE)
    set(in_file FALSE)
    foreach(line IN LISTS lines)
        if(line MATCHES "^File ")
            set(in_file FALSE)
            if(line MATCHES "^File '(.*/)?([^/]+)'$")
                if(CMAKE_MATCH_2 STREQUAL filename)
                    if(found)
                        message(FATAL_ERROR "Ambiguous coverage summary for ${filename}")
                    endif()
                    set(in_file TRUE)
                    set(found TRUE)
                    message(STATUS "${filename}")
                endif()
            endif()
        elseif(in_file AND line MATCHES "^Lines executed:([0-9]+[.][0-9]+)% of ([0-9]+)$")
            set(percent "${CMAKE_MATCH_1}")
            message(STATUS "${line}")
            if(percent LESS MIN_LINE_PERCENT)
                message(FATAL_ERROR "${filename}: ${percent}% below ${MIN_LINE_PERCENT}% line coverage")
            endif()
        elseif(in_file AND line MATCHES "^(Branches executed:|Taken at least once:|Calls executed:)")
            message(STATUS "${line}")
        endif()
    endforeach()
    if(NOT found OR NOT DEFINED percent)
        message(FATAL_ERROR "No line coverage summary for ${filename}")
    endif()
    unset(percent)
endforeach()

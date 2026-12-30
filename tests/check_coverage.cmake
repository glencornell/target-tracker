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

foreach(entry IN ITEMS
    "geotracker.dir/src/geographic_coordinate.cpp"
    "geotracker_validate.dir/apps/geotracker_validate.cpp"
    "geotracker_record_parser.dir/apps/record_parser.cpp"
    "target_tracker_cli.dir/apps/target_tracker.cpp")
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

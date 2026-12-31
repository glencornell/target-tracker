# Integration tests of the actual built utility. Fixtures are synthetic local data.
if(NOT DEFINED VALIDATOR OR NOT DEFINED TEST_WORK_DIR)
    message(FATAL_ERROR "VALIDATOR and TEST_WORK_DIR are required")
endif()

file(MAKE_DIRECTORY "${TEST_WORK_DIR}")
set(empty "${TEST_WORK_DIR}/empty.txt")
set(valid "${TEST_WORK_DIR}/valid.txt")
set(malformed "${TEST_WORK_DIR}/malformed.txt")
set(invalid "${TEST_WORK_DIR}/invalid.txt")
set(extra "${TEST_WORK_DIR}/extra.txt")
set(blank "${TEST_WORK_DIR}/blank.txt")
set(missing "${TEST_WORK_DIR}/missing-field.txt")
set(trailing "${TEST_WORK_DIR}/trailing.txt")
set(invalid_lon "${TEST_WORK_DIR}/invalid-lon.txt")
set(out_of_range_number "${TEST_WORK_DIR}/overflow.txt")
set(absent "${TEST_WORK_DIR}/does-not-exist.txt")
file(WRITE "${empty}" "")
file(WRITE "${valid}" "0,0\n 1.0 , -1.0 , 0 \r\n-90,180,-2")
file(WRITE "${malformed}" "0,0\nwat,0\n")
file(WRITE "${invalid}" "91,0\n")
file(WRITE "${extra}" "0,0,0,0\n")
file(WRITE "${blank}" "\n")
file(WRITE "${missing}" "0,\n")
file(WRITE "${trailing}" "0,0,\n")
file(WRITE "${invalid_lon}" "0,181\n")
file(WRITE "${out_of_range_number}" "0,0,1e999\n")
file(REMOVE "${absent}")

set(usage "Usage: geotracker-validate [FILE|-]\nValidate local geographic records; read stdin if FILE is omitted.\n")

function(check_case name input expected_code expected_output expected_error)
    execute_process(
        COMMAND "${VALIDATOR}" ${ARGN}
        INPUT_FILE "${input}"
        RESULT_VARIABLE actual_code
        OUTPUT_VARIABLE actual_output
        ERROR_VARIABLE actual_error
    )
    if(NOT "${actual_code}" STREQUAL "${expected_code}")
        message(FATAL_ERROR "${name}: exit ${actual_code}, expected ${expected_code}; stderr=${actual_error}")
    endif()
    if(NOT "${actual_output}" STREQUAL "${expected_output}")
        message(FATAL_ERROR "${name}: unexpected stdout: ${actual_output}")
    endif()
    if(NOT "${actual_error}" STREQUAL "${expected_error}")
        message(FATAL_ERROR "${name}: unexpected stderr: ${actual_error}")
    endif()
endfunction()

check_case(help "${empty}" 0 "${usage}" "" --help)
check_case(unknown_option "${empty}" 2 "" "${usage}" --unknown)
check_case(extra_argument "${empty}" 2 "" "${usage}" --help extra)
check_case(valid_stdin "${valid}" 0 "Validated 3 record(s).\n" "")
check_case(explicit_stdin "${valid}" 0 "Validated 3 record(s).\n" "" "-")
check_case(valid_file "${empty}" 0 "Validated 3 record(s).\n" "" "${valid}")
check_case(missing_file "${empty}" 1 "" "error: cannot open input file\n" "${absent}")
check_case(empty_input "${empty}" 1 "" "error: no records\n")
check_case(malformed_record "${malformed}" 1 "" "error: line 2: latitude is not a decimal number\n")
check_case(invalid_latitude "${invalid}" 1 "" "error: line 1: invalid latitude\n")
check_case(invalid_longitude "${invalid_lon}" 1 "" "error: line 1: invalid longitude\n")
check_case(extra_field "${extra}" 1 "" "error: line 1: expected two or three comma-separated fields\n")
check_case(blank_line "${blank}" 1 "" "error: line 1: expected two or three comma-separated fields\n")
check_case(missing_field "${missing}" 1 "" "error: line 1: longitude is not a decimal number\n")
check_case(trailing_comma "${trailing}" 1 "" "error: line 1: height is not a decimal number\n")
check_case(overflow "${out_of_range_number}" 1 "" "error: line 1: height is not a decimal number\n")

check_case(directory_input "${empty}" 1 "" "error: cannot open input file\n" "${TEST_WORK_DIR}")

# Decimal grammar and error paths, independent of the caller's locale.
file(WRITE "${TEST_WORK_DIR}/decimal.txt" "+0.5,-.5,1e2\n-0,+0,-2.5e-1\n")
file(WRITE "${TEST_WORK_DIR}/partial.txt" "1x,0\n")
file(WRITE "${TEST_WORK_DIR}/space-only.txt" "0, \t\n")
file(WRITE "${TEST_WORK_DIR}/nonfinite.txt" "0,0,NaN\n")
file(WRITE "${TEST_WORK_DIR}/infinity.txt" "0,inf\n")
file(WRITE "${TEST_WORK_DIR}/hexadecimal.txt" "0x1p0,0\n")
file(WRITE "${TEST_WORK_DIR}/bad-exponent.txt" "0e,0\n")
file(WRITE "${TEST_WORK_DIR}/internal-cr.txt" "0\r,0\n")
string(ASCII 11 vertical_tab)
file(WRITE "${TEST_WORK_DIR}/vertical-tab.txt" "${vertical_tab}0,0\n")
check_case(decimal "${TEST_WORK_DIR}/decimal.txt" 0 "Validated 2 record(s).\n" "")
check_case(partial "${TEST_WORK_DIR}/partial.txt" 1 "" "error: line 1: latitude is not a decimal number\n")
check_case(space_only "${TEST_WORK_DIR}/space-only.txt" 1 "" "error: line 1: longitude is not a decimal number\n")
check_case(nonfinite "${TEST_WORK_DIR}/nonfinite.txt" 1 "" "error: line 1: height is not a decimal number\n")
check_case(infinity "${TEST_WORK_DIR}/infinity.txt" 1 "" "error: line 1: longitude is not a decimal number\n")
check_case(hexadecimal "${TEST_WORK_DIR}/hexadecimal.txt" 1 "" "error: line 1: latitude is not a decimal number\n")
check_case(bad_exponent "${TEST_WORK_DIR}/bad-exponent.txt" 1 "" "error: line 1: latitude is not a decimal number\n")
check_case(internal_cr "${TEST_WORK_DIR}/internal-cr.txt" 1 "" "error: line 1: latitude is not a decimal number\n")
check_case(vertical_tab "${TEST_WORK_DIR}/vertical-tab.txt" 1 "" "error: line 1: latitude is not a decimal number\n")
execute_process(COMMAND "${VALIDATOR}" ""
    INPUT_FILE "${empty}" RESULT_VARIABLE actual_code
    OUTPUT_VARIABLE actual_output ERROR_VARIABLE actual_error)
if(NOT "${actual_code}" STREQUAL "2" OR
   NOT "${actual_output}" STREQUAL "" OR NOT "${actual_error}" STREQUAL "${usage}")
    message(FATAL_ERROR "empty argument: exit ${actual_code}, stderr=${actual_error}")
endif()

# Linux /dev/full is a deterministic way to exercise a write/flush failure.
if(EXISTS "/dev/full")
    foreach(mode IN ITEMS validate help)
        set(args)
        if(mode STREQUAL "help")
            set(args --help)
        endif()
        execute_process(
            COMMAND "${VALIDATOR}" ${args}
            INPUT_FILE "${valid}"
            OUTPUT_FILE /dev/full
            ERROR_VARIABLE actual_error
            RESULT_VARIABLE actual_code)
        if(NOT "${actual_code}" STREQUAL "1" OR
           NOT "${actual_error}" STREQUAL "error: output write failed\n")
            message(FATAL_ERROR "${mode} output failure: exit ${actual_code}, stderr=${actual_error}")
        endif()
    endforeach()
endif()

# Byte budget: limit excludes LF and includes an optional CR.
string(REPEAT " " 4093 pad)
file(WRITE "${TEST_WORK_DIR}/maximum-record.txt" "0,0${pad}\n")
file(WRITE "${TEST_WORK_DIR}/oversize-record.txt" "0,0\n0,0${pad} ")
check_case(maximum_record "${TEST_WORK_DIR}/maximum-record.txt" 0 "Validated 1 record(s).\n" "")
check_case(oversize_record "${TEST_WORK_DIR}/oversize-record.txt" 1 "" "error: line 2: record exceeds 4096 bytes\n")

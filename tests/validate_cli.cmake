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

# A directory is not a readable regular-record input. The standard library may
# report the error at open or at read time; either must fail without success output.
execute_process(COMMAND "${VALIDATOR}" "${TEST_WORK_DIR}" INPUT_FILE "${empty}"
    RESULT_VARIABLE directory_code OUTPUT_VARIABLE directory_output ERROR_VARIABLE directory_error)
if(NOT "${directory_code}" STREQUAL "1" OR NOT "${directory_output}" STREQUAL "" OR
   NOT ("${directory_error}" STREQUAL "error: cannot open input file\n" OR
        "${directory_error}" STREQUAL "error: input read failed\n"))
    message(FATAL_ERROR "directory input did not fail correctly")
endif()

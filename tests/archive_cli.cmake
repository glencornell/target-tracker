if(NOT DEFINED ARCHIVE_TOOL OR NOT DEFINED TEST_WORK_DIR)
    message(FATAL_ERROR "ARCHIVE_TOOL and TEST_WORK_DIR are required")
endif()

file(MAKE_DIRECTORY "${TEST_WORK_DIR}")
set(valid "${TEST_WORK_DIR}/valid.txt")
set(mixed "${TEST_WORK_DIR}/mixed.txt")
set(invalid "${TEST_WORK_DIR}/invalid.txt")
set(empty "${TEST_WORK_DIR}/empty.txt")
set(absent "${TEST_WORK_DIR}/does-not-exist.txt")
file(WRITE "${valid}" "0,0\n1,-1,0\r\n-90,180,-2")
file(WRITE "${mixed}" "0,0\nwat,0\n0,0,0\n91,0\n")
file(WRITE "${invalid}" "0,NaN\n")
file(WRITE "${empty}" "")
file(REMOVE "${absent}")

set(usage "Usage: target-tracker FILE\nInspect an archived geographic record file; report aggregate data quality only.\n       target-tracker --live [--max-age-ms N] [--show-positions]\n")

function(check_case name code output error)
    execute_process(COMMAND "${ARCHIVE_TOOL}" ${ARGN}
        RESULT_VARIABLE actual_code OUTPUT_VARIABLE actual_output ERROR_VARIABLE actual_error)
    if(NOT "${actual_code}" STREQUAL "${code}" OR
       NOT "${actual_output}" STREQUAL "${output}" OR
       NOT "${actual_error}" STREQUAL "${error}")
        message(FATAL_ERROR "${name}: exit=${actual_code}, stdout=${actual_output}, stderr=${actual_error}")
    endif()
endfunction()

check_case(help 0 "${usage}" "" --help)
check_case(no_argument 2 "" "${usage}")
check_case(stdin_rejected 2 "" "${usage}" -)
check_case(unknown_option 2 "" "${usage}" --unknown)
check_case(extra_argument 2 "" "${usage}" "${valid}" extra)
check_case(valid 0 "Records: 3\nValid: 3\nInvalid: 0\nHeight present: 2\nHeight absent: 1\n" "" "${valid}")
check_case(mixed 1 "Records: 4\nValid: 2\nInvalid: 2\nHeight present: 1\nHeight absent: 1\n" "error: first invalid record at line 2: latitude is not a decimal number\n" "${mixed}")
check_case(invalid 1 "Records: 1\nValid: 0\nInvalid: 1\nHeight present: 0\nHeight absent: 0\n" "error: first invalid record at line 1: longitude is not a decimal number\n" "${invalid}")
check_case(empty 1 "" "error: no records\n" "${empty}")
check_case(missing 1 "" "error: cannot open input file\n" "${absent}")
check_case(directory 1 "" "error: cannot open input file\n" "${TEST_WORK_DIR}")

execute_process(COMMAND "${ARCHIVE_TOOL}" ""
    RESULT_VARIABLE actual_code OUTPUT_VARIABLE actual_output ERROR_VARIABLE actual_error)
if(NOT "${actual_code}" STREQUAL "2" OR NOT "${actual_output}" STREQUAL "" OR
   NOT "${actual_error}" STREQUAL "${usage}")
    message(FATAL_ERROR "empty argument: exit=${actual_code}, stderr=${actual_error}")
endif()

if(EXISTS "/dev/full")
    foreach(arg IN ITEMS --help "${valid}")
        execute_process(COMMAND "${ARCHIVE_TOOL}" "${arg}"
            RESULT_VARIABLE actual_code OUTPUT_FILE /dev/full ERROR_VARIABLE actual_error)
        if(NOT "${actual_code}" STREQUAL "1" OR
           NOT "${actual_error}" STREQUAL "error: output write failed\n")
            message(FATAL_ERROR "output failure: exit=${actual_code}, stderr=${actual_error}")
        endif()
    endforeach()
endif()

# Additional contract and privacy cases.
set(missing_height "${TEST_WORK_DIR}/missing-height.txt")
set(all_invalid "${TEST_WORK_DIR}/all-invalid.txt")
set(first_invalid "${TEST_WORK_DIR}/first-invalid.txt")
set(trailing "${TEST_WORK_DIR}/trailing.txt")
file(WRITE "${missing_height}" "2,-2\n3,-3")
file(WRITE "${all_invalid}" "bad,1\n0,NaN\n")
file(WRITE "${first_invalid}" "bad,0\n4,-4,0\n")
file(WRITE "${trailing}" "5,-5\n6,")
file(READ "${first_invalid}" before)
check_case(missing_height 0 "Records: 2\nValid: 2\nInvalid: 0\nHeight present: 0\nHeight absent: 2\n" "" "${missing_height}")
check_case(all_invalid 1 "Records: 2\nValid: 0\nInvalid: 2\nHeight present: 0\nHeight absent: 0\n" "error: first invalid record at line 1: latitude is not a decimal number\n" "${all_invalid}")
check_case(first_invalid_then_valid 1 "Records: 2\nValid: 1\nInvalid: 1\nHeight present: 1\nHeight absent: 0\n" "error: first invalid record at line 1: latitude is not a decimal number\n" "${first_invalid}")
check_case(malformed_trailing 1 "Records: 2\nValid: 1\nInvalid: 1\nHeight present: 0\nHeight absent: 1\n" "error: first invalid record at line 2: longitude is not a decimal number\n" "${trailing}")
file(READ "${first_invalid}" after)
if(NOT "${before}" STREQUAL "${after}")
    message(FATAL_ERROR "Archive inspection modified the input file")
endif()

string(REPEAT " " 4093 pad)
file(WRITE "${TEST_WORK_DIR}/maximum-record.txt" "0,0${pad}\n")
file(WRITE "${TEST_WORK_DIR}/oversize-record.txt" "0,0\n0,0${pad} ")
check_case(maximum_record 0 "Records: 1\nValid: 1\nInvalid: 0\nHeight present: 0\nHeight absent: 1\n" "" "${TEST_WORK_DIR}/maximum-record.txt")
check_case(oversize_record 1 "" "error: line 2: record exceeds 4096 bytes\n" "${TEST_WORK_DIR}/oversize-record.txt")

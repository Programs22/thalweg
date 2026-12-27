# Runs PROGRAM with OPTIONS and fails unless EXPECTED_EXIT and EXPECTED_TEXT both match.
separate_arguments(OPTIONS)

execute_process(
    COMMAND "${PROGRAM}" ${OPTIONS}
    RESULT_VARIABLE exit_code
    OUTPUT_VARIABLE output
    ERROR_VARIABLE output)

if(NOT exit_code STREQUAL EXPECTED_EXIT)
    message(FATAL_ERROR "Expected exit code ${EXPECTED_EXIT}, got ${exit_code}:\n${output}")
endif()

string(FIND "${output}" "${EXPECTED_TEXT}" position)

if(position EQUAL -1)
    message(FATAL_ERROR "Expected '${EXPECTED_TEXT}' in:\n${output}")
endif()

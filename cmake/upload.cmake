# Flashes the built firmware; run by cmake --install.

# The PCSTATS_PORT environment variable overrides the configured port.
if(DEFINED ENV{PCSTATS_PORT})
    set(PCSTATS_PORT "$ENV{PCSTATS_PORT}")
endif()

if(NOT EXISTS "${BUILD_DIR}/pc_stats.ino.bin")
    message(FATAL_ERROR "No firmware in ${BUILD_DIR}. Run cmake --build first.")
endif()

message(STATUS "Uploading pc_stats to ${PCSTATS_PORT}")

execute_process(COMMAND         "${ARDUINO_CLI}" upload
                                --fqbn      "${PCSTATS_FQBN}"
                                --input-dir "${BUILD_DIR}"
                                --port      "${PCSTATS_PORT}"
                                "${SKETCH_DIR}"
                RESULT_VARIABLE upload_result)

if(NOT upload_result EQUAL 0)
    message(FATAL_ERROR "Upload failed (${upload_result}). Is ${PCSTATS_PORT} the right port, and is it free? "
                        "Serial monitors and UPS software can hold it.")
endif()

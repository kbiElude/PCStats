# Gathers a release as one folder and one zip: the program from the install folder, the firmware image, the docs and the
# licenses. Run by cmake --install --component release, after cmake --install.

set(FIRMWARE_NAME "pc_stats_cores3_se.bin")

# The PCSTATS_RELEASE_DIR environment variable overrides where the release is built.
if(DEFINED ENV{PCSTATS_RELEASE_DIR})
    set(OUTPUT_DIR "$ENV{PCSTATS_RELEASE_DIR}")
else()
    set(OUTPUT_DIR "${REPOSITORY_DIR}/release")
endif()

if(NOT EXISTS "${CMAKE_INSTALL_PREFIX}/PCStatsConsole.exe")
    message(FATAL_ERROR "No program in ${CMAKE_INSTALL_PREFIX}. Run cmake --build and cmake --install first.")
endif()

if(NOT EXISTS "${FIRMWARE_IMAGE}")
    message(FATAL_ERROR "No firmware image at ${FIRMWARE_IMAGE}. Run cmake --build first.")
endif()

# The commit the release comes from, so that the source of the firmware can be found again.
execute_process(COMMAND           git describe --always --dirty --abbrev=7
                WORKING_DIRECTORY "${REPOSITORY_DIR}"
                OUTPUT_VARIABLE   SOURCE_VERSION
                OUTPUT_STRIP_TRAILING_WHITESPACE
                RESULT_VARIABLE   describe_result
                ERROR_QUIET)

if(NOT describe_result EQUAL 0)
    set(SOURCE_VERSION "unknown")
endif()

if(SOURCE_VERSION STREQUAL "unknown" OR SOURCE_VERSION MATCHES "-dirty$")
    message(WARNING "The release does not match a commit (${SOURCE_VERSION}): commit first to be able to trace it.")
endif()

set(RELEASE_NAME "PCStats-win64-${SOURCE_VERSION}")
set(RELEASE_DIR  "${OUTPUT_DIR}/${RELEASE_NAME}")

message(STATUS "Building ${RELEASE_DIR}")

file(REMOVE_RECURSE "${RELEASE_DIR}")
file(REMOVE         "${OUTPUT_DIR}/${RELEASE_NAME}.zip"
                    "${OUTPUT_DIR}/${RELEASE_NAME}.zip.sha256")

# Only the program and its runtime: the install folder also holds the repository readme.
file(GLOB program_file_vec
     "${CMAKE_INSTALL_PREFIX}/*.dll"
     "${CMAKE_INSTALL_PREFIX}/*.exe")

file(COPY ${program_file_vec}
     DESTINATION "${RELEASE_DIR}")
file(COPY "${REPOSITORY_DIR}/LICENSE"
          "${REPOSITORY_DIR}/THIRD_PARTY_LICENSES.txt"
          "${REPOSITORY_DIR}/docs"
     DESTINATION "${RELEASE_DIR}")

file(MAKE_DIRECTORY "${RELEASE_DIR}/firmware")
file(COPY_FILE "${FIRMWARE_IMAGE}"
               "${RELEASE_DIR}/firmware/${FIRMWARE_NAME}")

file(SHA256 "${RELEASE_DIR}/firmware/${FIRMWARE_NAME}" firmware_hash)
file(WRITE  "${RELEASE_DIR}/firmware/SHA256SUMS.txt"
            "${firmware_hash} *${FIRMWARE_NAME}\n")

configure_file("${REPOSITORY_DIR}/cmake/release_readme.md.in"
               "${RELEASE_DIR}/README.md"
               @ONLY)

execute_process(COMMAND           "${CMAKE_COMMAND}" -E tar cf "${RELEASE_NAME}.zip" --format=zip "${RELEASE_NAME}"
                WORKING_DIRECTORY "${OUTPUT_DIR}"
                RESULT_VARIABLE   zip_result)

if(NOT zip_result EQUAL 0)
    message(FATAL_ERROR "Could not create ${OUTPUT_DIR}/${RELEASE_NAME}.zip (${zip_result}).")
endif()

file(SHA256 "${OUTPUT_DIR}/${RELEASE_NAME}.zip" zip_hash)
file(WRITE  "${OUTPUT_DIR}/${RELEASE_NAME}.zip.sha256"
            "${zip_hash} *${RELEASE_NAME}.zip\n")

message(STATUS "Release ready: ${OUTPUT_DIR}/${RELEASE_NAME}.zip")

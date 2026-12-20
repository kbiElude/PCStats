set(PCSTATS_FQBN "m5stack:esp32:m5stack_cores3" CACHE STRING "Arduino board identifier")
set(PCSTATS_PORT "COM3"                         CACHE STRING "Serial port used by cmake --install")

find_program(ARDUINO_CLI
             NAMES arduino-cli
             HINTS "$ENV{LOCALAPPDATA}/Programs/Arduino IDE/resources/app/lib/backend/resources"
                   "$ENV{ProgramFiles}/Arduino IDE/resources/app/lib/backend/resources"
             REQUIRED)

set(BUILD_DIR  "${PROJECT_BINARY_DIR}/sketch")
set(SKETCH_DIR "${PROJECT_BINARY_DIR}/sketch_source/pc_stats")

# The whole flash in one file, to be written at address 0; the release step publishes it.
set(PCSTATS_FIRMWARE_IMAGE "${BUILD_DIR}/pc_stats.ino.merged.bin" PARENT_SCOPE)

# The firmware sources are attached to the target only so that an IDE shows them; arduino-cli compiles them.
file(GLOB_RECURSE firmware_source_vec CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
     "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
     "${CMAKE_CURRENT_SOURCE_DIR}/*.ino")

# Runs on every build; arduino-cli decides what needs recompiling.
add_custom_target(DeviceFirmware ALL
                  COMMAND "${CMAKE_COMMAND}"
                          "-DSKETCH_DIR=${SKETCH_DIR}"
                          "-DREPOSITORY_DIR=${PROJECT_SOURCE_DIR}"
                          -P "${PROJECT_SOURCE_DIR}/cmake/assemble_sketch.cmake"
                  COMMAND "${ARDUINO_CLI}" compile
                          --fqbn       "${PCSTATS_FQBN}"
                          --build-path "${BUILD_DIR}"
                          "${SKETCH_DIR}"
                  COMMENT "Compiling the firmware for ${PCSTATS_FQBN}"
                  USES_TERMINAL
                  VERBATIM
                  SOURCES ${firmware_source_vec})

pcstats_show_source_tree(DeviceFirmware "${CMAKE_CURRENT_SOURCE_DIR}")

set_target_properties(DeviceFirmware PROPERTIES FOLDER "Device")

# Flashing happens only when this component is asked for: a plain cmake --install must not touch the board.
install(CODE "
    set(ARDUINO_CLI  [==[${ARDUINO_CLI}]==])
    set(BUILD_DIR    [==[${BUILD_DIR}]==])
    set(PCSTATS_FQBN [==[${PCSTATS_FQBN}]==])
    set(PCSTATS_PORT [==[${PCSTATS_PORT}]==])
    set(SKETCH_DIR   [==[${SKETCH_DIR}]==])
"
        COMPONENT device
        EXCLUDE_FROM_ALL)
install(SCRIPT "${PROJECT_SOURCE_DIR}/cmake/upload.cmake"
        COMPONENT device
        EXCLUDE_FROM_ALL)

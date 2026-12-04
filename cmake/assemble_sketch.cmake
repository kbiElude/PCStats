# Mirrors the device and protocol folders into SKETCH_DIR in the layout Arduino needs: the .ino at the root, both
# folders side by side under src/, so that relative includes hold there too. Only changed files are rewritten; files
# without a source are removed. Run with cmake -P.

set(expected_files "")

file(GLOB_RECURSE source_files
     RELATIVE "${REPOSITORY_DIR}"
     "${REPOSITORY_DIR}/device/*.c"
     "${REPOSITORY_DIR}/device/*.cpp"
     "${REPOSITORY_DIR}/device/*.h"
     "${REPOSITORY_DIR}/device/*.ino"
     "${REPOSITORY_DIR}/protocol/*.cpp"
     "${REPOSITORY_DIR}/protocol/*.h")

foreach(source_file IN LISTS source_files)
    if(source_file MATCHES "\\.ino$")
        get_filename_component(sketch_file "${source_file}" NAME)
    else()
        set(sketch_file "src/${source_file}")
    endif()

    file(READ "${REPOSITORY_DIR}/${source_file}" source_text)

    # #line makes compiler messages name the repository file instead of the copy.
    set(sketch_text "#line 1 \"${REPOSITORY_DIR}/${source_file}\"\n${source_text}")
    set(old_text    "")

    if(EXISTS "${SKETCH_DIR}/${sketch_file}")
        file(READ "${SKETCH_DIR}/${sketch_file}" old_text)
    endif()

    if(NOT old_text STREQUAL sketch_text)
        file(WRITE "${SKETCH_DIR}/${sketch_file}" "${sketch_text}")
    endif()

    list(APPEND expected_files "${sketch_file}")
endforeach()

file(GLOB_RECURSE sketch_files RELATIVE "${SKETCH_DIR}" "${SKETCH_DIR}/*")

foreach(sketch_file IN LISTS sketch_files)
    if(NOT sketch_file IN_LIST expected_files)
        file(REMOVE "${SKETCH_DIR}/${sketch_file}")
    endif()
endforeach()

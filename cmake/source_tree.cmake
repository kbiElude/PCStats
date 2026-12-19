# Makes an IDE show the files of a target in the same folders as on disk, instead of in one flat list.
#
# in_target: a target that already has its sources.
# in_root:   the folder the file paths are shown relative to; every file of the target must be below it.
function(pcstats_show_source_tree in_target in_root)
    get_target_property(source_vec ${in_target} SOURCES)

    source_group(TREE "${in_root}" FILES ${source_vec})
endfunction()

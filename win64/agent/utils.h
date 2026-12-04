#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace PCStats::Win64::Agent::Utils
{
    // In UTF-8; "PC" if Windows will not say.
    std::string get_computer_name();
    // The name of an executable without its extension, in UTF-8.
    std::string get_program_name(const wchar_t* in_file_name_ptr,
                                 const size_t   in_n_characters);
    // Stays the same for a name; never zero.
    uint32_t    make_host_id    (const std::string& in_name);
    std::string to_utf8         (const wchar_t*     in_text_ptr,
                                 const size_t       in_n_characters);
}

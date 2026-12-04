#pragma once

#include <cstdint>
#include <string>

namespace PCStats::Win64::Agent::Utils
{
    // In UTF-8; "PC" if Windows will not say.
    std::string get_computer_name();
    // Stays the same for a name; never zero.
    uint32_t make_host_id(const std::string& in_name);
}

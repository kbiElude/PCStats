#pragma once

#include <string>

#include "../agent/types.h"

namespace PCStats::Win64::Console
{
    // Reads the console tool's options.
    class CommandLineParser
    {
    public:
        static const char* get_usage_ptr();
        // False, with the reason, if the arguments cannot be understood.
        static bool parse(const int             in_n_arguments,
                          const char* const*    in_argument_ptr_ptr,
                          Agent::AgentSettings* out_settings_ptr,
                          std::string*          out_error_ptr);
    };
}

#include "command_line_parser.h"

const char* PCStats::Win64::Console::CommandLineParser::get_usage_ptr()
{
    return "Usage: PCStatsConsole [--board <ip>] [--no-processes]\n"
           "  --board <ip>    connect to the board at this address instead of searching the network\n"
           "  --no-processes  do not send the list of running programs\n";
}

bool PCStats::Win64::Console::CommandLineParser::parse(const int             in_n_arguments,
                                                       const char* const*    in_argument_ptr_ptr,
                                                       Agent::AgentSettings* out_settings_ptr,
                                                       std::string*          out_error_ptr)
{
    bool result = true;

    // The first argument is the program.
    for (int n_argument = 1; n_argument < in_n_arguments && result; n_argument++)
    {
        const std::string argument  = in_argument_ptr_ptr[n_argument];
        const bool        has_value = (n_argument + 1 < in_n_arguments);

        if (argument == "--board" &&
            has_value)
        {
            n_argument++;

            out_settings_ptr->board_ip_address = in_argument_ptr_ptr[n_argument];
        }
        else
        if (argument == "--no-processes")
        {
            out_settings_ptr->is_process_list_enabled = false;
        }
        else
        {
            *out_error_ptr = "cannot understand " +
                             argument;
            result         = false;
        }
    }

    return result;
}

#include <chrono>
#include <cstdio>
#include <string>
#include <thread>

#include "../agent/board_tcp_connection_manager.h"
#include "command_line_parser.h"
#include "console_status_printer.h"
#include "utils.h"

int main(int          in_n_arguments,
         const char** in_argument_ptr_ptr)
{
    constexpr std::chrono::milliseconds POLL_INTERVAL(100);

    std::string                          error;
    PCStats::Win64::Agent::AgentSettings settings;
    int                                  result = 0;

    const bool is_understood = PCStats::Win64::Console::CommandLineParser::parse(in_n_arguments,
                                                                                 in_argument_ptr_ptr,
                                                                                 &settings,
                                                                                 &error);

    if (is_understood)
    {
        PCStats::Win64::Agent::BoardTcpConnectionManager manager(settings);
        PCStats::Win64::Console::ConsoleStatusPrinter    printer;

        PCStats::Win64::Console::Utils::catch_interrupts();

        std::printf  ("PCStats: press Ctrl+C to stop.\n");
        manager.start();

        while (PCStats::Win64::Console::Utils::is_interrupted() == false)
        {
            const PCStats::Win64::Agent::AgentStatus status = manager.get_status();

            printer.print              (status);
            std::this_thread::sleep_for(POLL_INTERVAL);
        }

        manager.stop();
    }
    else
    {
        const char* usage_ptr = PCStats::Win64::Console::CommandLineParser::get_usage_ptr();

        std::fprintf(stderr,
                     "%s\n%s",
                     error.c_str(),
                     usage_ptr);

        result = 1;
    }

    return result;
}

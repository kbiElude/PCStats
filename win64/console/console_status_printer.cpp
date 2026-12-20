#include "console_status_printer.h"

#include <cstdio>
#include <cstdlib>

void PCStats::Win64::Console::ConsoleStatusPrinter::print(const Agent::AgentStatus& in_status)
{
    const bool is_changed = m_has_printed            == false                      ||
                            in_status.state          != m_printed.state            ||
                            in_status.sample_rate_hz != m_printed.sample_rate_hz   ||
                            in_status.last_error     != m_printed.last_error;

    if (is_changed)
    {
        switch (in_status.state)
        {
            case Agent::AgentState::CONNECTED:
            {
                if (in_status.sample_rate_hz > 0)
                {
                    std::printf("Sending to %s, %u times a second.\n",
                                in_status.board_ip_address.c_str(),
                                in_status.sample_rate_hz);
                }
                else
                {
                    std::printf("Connected to %s.\n",
                                in_status.board_ip_address.c_str() );
                }

                break;
            }

            case Agent::AgentState::CONNECTING:
            {
                std::printf("Connecting to %s...\n",
                            in_status.board_ip_address.c_str() );

                break;
            }

            case Agent::AgentState::SEARCHING:
            {
                // Repeated failures read the same, so each is printed once.
                if (in_status.last_error.empty() )
                {
                    std::printf("Searching for the board...\n");
                }
                else
                if (in_status.last_error != m_printed.last_error)
                {
                    std::printf("Searching for the board: %s.\n",
                                in_status.last_error.c_str() );
                }

                break;
            }

            case Agent::AgentState::STOPPED:
            {
                std::printf("Stopped.\n");

                break;
            }

            default:
            {
                ::abort();
            }
        }

        std::fflush(stdout);

        m_has_printed = true;
        m_printed     = in_status;
    }
}

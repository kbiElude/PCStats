#pragma once

#include "../agent/types.h"

namespace PCStats::Win64::Console
{
    // Prints a line whenever the connection, its rate or its error changes.
    class ConsoleStatusPrinter
    {
    public:
        void print(const Agent::AgentStatus& in_status);

    private:
        bool               m_has_printed = false;
        Agent::AgentStatus m_printed;
    };
}

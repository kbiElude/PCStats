#include "utils.h"

#include <atomic>

#include <windows.h>

namespace PCStats::Win64::Console::Utils
{
    // Set by a thread of Windows' own.
    static std::atomic<bool> g_is_interrupted{false};

    static BOOL WINAPI on_control_event(DWORD)
    {
        g_is_interrupted = true;

        return TRUE;
    }
}

void PCStats::Win64::Console::Utils::catch_interrupts()
{
    ::SetConsoleCtrlHandler(&on_control_event,
                            TRUE);
}

bool PCStats::Win64::Console::Utils::is_interrupted()
{
    return g_is_interrupted;
}

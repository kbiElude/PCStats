#pragma once

namespace PCStats::Win64::Console::Utils
{
    // From then on Ctrl+C and closing the window are noted instead of ending the program.
    void catch_interrupts();
    bool is_interrupted  ();
}

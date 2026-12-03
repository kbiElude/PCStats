#pragma once

#include <cstdint>

#include "../ui/screens/i_screen.h"

namespace PCStats::Device::App
{
    // Drives one window of the application.
    class IWindowController
    {
    public:
        virtual ~IWindowController() = default;

        // The screen to show; may change while the window is open.
        virtual UI::Screens::IScreen& get_screen()                         = 0;
        // Called each time the window is opened.
        virtual void                  on_enter  ()                         = 0;
        virtual void                  tick      (const uint32_t in_now_ms) = 0;
    };
}

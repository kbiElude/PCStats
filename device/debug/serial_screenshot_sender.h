#pragma once

#include "../ui/core/screen_renderer.h"
#include "../ui/screens/i_screen.h"

namespace PCStats::Device::Debug
{
    // Answers a screen request received over USB with its pixels (see tools/capture_screen.py).
    // A digit asks for the drawn frame; a letter ('a' = screen 0) for what the panel holds after showing it.
    class SerialScreenshotSender
    {
    public:
        bool poll_request(uint32_t*                   out_screen_index_ptr,
                          bool*                       out_is_from_panel_ptr);
        void send        (UI::Core::ScreenRenderer&   in_renderer,
                          const UI::Screens::IScreen& in_screen,
                          const bool                  in_is_from_panel);

    private:
        static void write_all(const uint8_t* in_data_ptr,
                              const size_t   in_n_bytes);
    };
}

#pragma once

#include <string>

#include "../ui/core/screen_renderer.h"
#include "../ui/screens/i_screen.h"
#include "types.h"

namespace PCStats::Device::Debug
{
    // Line commands over USB for screenshots, simulated touches and a dropped Wi-Fi link (see tools/remote_control.py):
    // "Q", "T", "G <screen>", "F <screen>", "C", "D <x> <y>", "U", "W".
    class SerialRemoteControl
    {
    public:
        bool poll_command     (RemoteCommand*              out_command_ptr);
        void send_frame       (UI::Core::ScreenRenderer&   in_renderer,
                               const UI::Screens::IScreen& in_screen);
        void send_panel       (UI::Core::ScreenRenderer&   in_renderer);
        void send_render_time (const uint32_t              in_render_us);
        void send_screen_index(const uint32_t              in_screen_index);

    private:
        static bool parse_line       (const std::string& in_line,
                                      RemoteCommand*     out_command_ptr);
        static void send_frame_header();
        static void write_all        (const uint8_t*     in_data_ptr,
                                      const size_t       in_n_bytes);
        static void write_frame_chunk(const uint8_t*     in_data_ptr,
                                      size_t             in_n_bytes);

        std::string m_line;
    };
}

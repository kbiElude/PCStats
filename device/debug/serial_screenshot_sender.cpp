#include "serial_screenshot_sender.h"

#include <Arduino.h>

#include "../ui/core/theme.h"

bool PCStats::Device::Debug::SerialScreenshotSender::poll_request(uint32_t* out_screen_index_ptr,
                                                                  bool*     out_is_from_panel_ptr)
{
    bool result = false;

    if (Serial.available() > 0)
    {
        const int received = Serial.read();

        if (received >= '0' &&
            received <= '9')
        {
            *out_is_from_panel_ptr = false;
            *out_screen_index_ptr  = static_cast<uint32_t>(received - '0');
            result                 = true;
        }
        else
        if (received >= 'a' &&
            received <= 'j')
        {
            *out_is_from_panel_ptr = true;
            *out_screen_index_ptr  = static_cast<uint32_t>(received - 'a');
            result                 = true;
        }
    }

    return result;
}

void PCStats::Device::Debug::SerialScreenshotSender::send(UI::Core::ScreenRenderer&   in_renderer,
                                                          const UI::Screens::IScreen& in_screen,
                                                          const bool                  in_is_from_panel)
{
    const UI::Core::FrameChunkSink sink_func = [](const uint8_t* in_data_ptr,
                                                  size_t         in_n_bytes)
    {
        write_all(in_data_ptr,
                  in_n_bytes);
    };

    if (in_is_from_panel)
    {
        in_renderer.render(in_screen);
    }

    Serial.printf("PCSHOT %ld %ld\n",
                  static_cast<long>(UI::Core::Theme::SCREEN_WIDTH),
                  static_cast<long>(UI::Core::Theme::SCREEN_HEIGHT) );

    if (in_is_from_panel)
    {
        in_renderer.capture_panel(sink_func);
    }
    else
    {
        in_renderer.capture(in_screen,
                            sink_func);
    }

    Serial.flush();
}

void PCStats::Device::Debug::SerialScreenshotSender::write_all(const uint8_t* in_data_ptr,
                                                               const size_t   in_n_bytes)
{
    constexpr size_t   N_MAX_BYTES_PER_WRITE = 512;
    constexpr uint32_t STALL_TIMEOUT_MS      = 2000;

    uint32_t last_progress_ms = millis();
    size_t   n_written_bytes  = 0;

    // USB accepts partial writes; give up if the host stops reading.
    while (n_written_bytes           <  in_n_bytes       &&
           millis() - last_progress_ms <  STALL_TIMEOUT_MS)
    {
        const size_t n_left_bytes   = in_n_bytes - n_written_bytes;
        const size_t n_wanted_bytes = (n_left_bytes < N_MAX_BYTES_PER_WRITE) ? n_left_bytes
                                                                             : N_MAX_BYTES_PER_WRITE;
        const size_t n_new_bytes    = Serial.write(in_data_ptr + n_written_bytes,
                                                   n_wanted_bytes);

        if (n_new_bytes != 0)
        {
            last_progress_ms  = millis();
            n_written_bytes  += n_new_bytes;
        }
    }
}

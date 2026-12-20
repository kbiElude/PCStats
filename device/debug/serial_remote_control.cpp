#include "serial_remote_control.h"

#include <Arduino.h>

#include "../ui/core/theme.h"

bool PCStats::Device::Debug::SerialRemoteControl::parse_line(const std::string& in_line,
                                                             RemoteCommand*     out_command_ptr)
{
    const char command_char = in_line.empty() ? '\0'
                                              : in_line[0];
    bool       result       = false;
    long       x            = 0;
    long       y            = 0;
    unsigned   screen_index = 0;

    switch (command_char)
    {
        case 'C':
        {
            out_command_ptr->type = RemoteCommandType::READ_PANEL;
            result                = true;

            break;
        }

        case 'D':
        {
            result = (std::sscanf(in_line.c_str(), "D %ld %ld", &x, &y) == 2);

            out_command_ptr->position.x = static_cast<int32_t>(x);
            out_command_ptr->position.y = static_cast<int32_t>(y);
            out_command_ptr->type       = RemoteCommandType::TOUCH_DOWN;

            break;
        }

        case 'F':
        {
            result = (std::sscanf(in_line.c_str(), "F %u", &screen_index) == 1);

            out_command_ptr->screen_index = screen_index;
            out_command_ptr->type         = RemoteCommandType::SEND_FRAME;

            break;
        }

        case 'G':
        {
            result = (std::sscanf(in_line.c_str(), "G %u", &screen_index) == 1);

            out_command_ptr->screen_index = screen_index;
            out_command_ptr->type         = RemoteCommandType::SHOW_SCREEN;

            break;
        }

        case 'Q':
        {
            out_command_ptr->type = RemoteCommandType::QUERY_SCREEN;
            result                = true;

            break;
        }

        case 'T':
        {
            out_command_ptr->type = RemoteCommandType::QUERY_RENDER_TIME;
            result                = true;

            break;
        }

        case 'U':
        {
            out_command_ptr->type = RemoteCommandType::TOUCH_UP;
            result                = true;

            break;
        }

        case 'W':
        {
            out_command_ptr->type = RemoteCommandType::DROP_WIFI;
            result                = true;

            break;
        }

        default:
        {
            break;
        }
    }

    return result;
}

bool PCStats::Device::Debug::SerialRemoteControl::poll_command(RemoteCommand* out_command_ptr)
{
    constexpr size_t N_MAX_LINE_CHARACTERS = 32;

    bool result = false;

    // At most one command per call, so that each one takes effect before the next.
    while (result             == false &&
           Serial.available() >  0)
    {
        const char received = static_cast<char>(Serial.read() );

        if (received == '\n')
        {
            result = parse_line(m_line,
                                out_command_ptr);

            m_line.clear();
        }
        else
        if (m_line.size() < N_MAX_LINE_CHARACTERS)
        {
            m_line += received;
        }
    }

    return result;
}

void PCStats::Device::Debug::SerialRemoteControl::send_frame(UI::Core::ScreenRenderer&   in_renderer,
                                                             const UI::Screens::IScreen& in_screen)
{
    send_frame_header();

    // No flush after a frame: it can discard buffered bytes (see write_all).
    in_renderer.capture(in_screen,
                        &SerialRemoteControl::write_frame_chunk);
}

void PCStats::Device::Debug::SerialRemoteControl::send_frame_header()
{
    Serial.printf("PCSHOT %ld %ld\n",
                  static_cast<long>(UI::Core::Theme::SCREEN_WIDTH),
                  static_cast<long>(UI::Core::Theme::SCREEN_HEIGHT) );
}

void PCStats::Device::Debug::SerialRemoteControl::send_panel(UI::Core::ScreenRenderer& in_renderer)
{
    send_frame_header();

    in_renderer.capture_panel(&SerialRemoteControl::write_frame_chunk);
}

void PCStats::Device::Debug::SerialRemoteControl::send_render_time(const uint32_t in_render_us)
{
    Serial.printf("PCTIME %lu\n",
                  static_cast<unsigned long>(in_render_us) );
    Serial.flush ();
}

void PCStats::Device::Debug::SerialRemoteControl::send_screen_index(const uint32_t in_screen_index)
{
    Serial.printf("PCSCREEN %lu\n",
                  static_cast<unsigned long>(in_screen_index) );
    Serial.flush ();
}

void PCStats::Device::Debug::SerialRemoteControl::write_all(const uint8_t* in_data_ptr,
                                                            const size_t   in_n_bytes)
{
    constexpr uint32_t STALL_TIMEOUT_MS = 2000;

    uint32_t last_progress_ms = ::millis();
    size_t   n_written_bytes  = 0;

    // Never write more than there is room for: while USB momentarily looks unplugged (seen during Wi-Fi
    // activity), write() discards the excess yet reports it as sent. Give up if the host stops reading.
    while (n_written_bytes               <  in_n_bytes       &&
           ::millis() - last_progress_ms <  STALL_TIMEOUT_MS)
    {
        const size_t n_left_bytes = in_n_bytes - n_written_bytes;
        const size_t n_room_bytes = static_cast<size_t>(Serial.availableForWrite() );

        const size_t n_wanted_bytes = (n_left_bytes < n_room_bytes) ? n_left_bytes
                                                                    : n_room_bytes;

        if (n_wanted_bytes != 0)
        {
            const size_t n_new_bytes = Serial.write(in_data_ptr + n_written_bytes,
                                                    n_wanted_bytes);

            if (n_new_bytes != 0)
            {
                last_progress_ms  = ::millis();
                n_written_bytes  += n_new_bytes;
            }
        }
    }
}

void PCStats::Device::Debug::SerialRemoteControl::write_frame_chunk(const uint8_t* in_data_ptr,
                                                                    size_t         in_n_bytes)
{
    write_all(in_data_ptr,
              in_n_bytes);
}

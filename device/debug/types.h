#pragma once

#include <cstdint>

#include "../ui/core/types.h"

namespace PCStats::Device::Debug
{
    enum class RemoteCommandType
    {
        DROP_WIFI,
        QUERY_RENDER_TIME,
        QUERY_SCREEN,
        READ_PANEL,
        SEND_FRAME,
        SHOW_SCREEN,
        TOUCH_DOWN,
        TOUCH_UP
    };

    struct RemoteCommand
    {
        UI::Core::Point   position;
        uint32_t          screen_index = 0;
        RemoteCommandType type         = RemoteCommandType::QUERY_SCREEN;
    };
}

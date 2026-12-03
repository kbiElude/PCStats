#pragma once

#include <cstdint>
#include <functional>

#include "../core/types.h"

namespace PCStats::Device::UI::Widgets
{
    typedef std::function<void()> ActionFunc;

    struct ButtonStyle
    {
        uint32_t           fill_color         = 0;
        bool               has_preview        = false;
        UI::Core::FontSize label_size         = UI::Core::FontSize::BODY;
        uint32_t           pressed_fill_color = 0;
        uint32_t           text_color         = 0;
    };

    struct NetworkRowContent
    {
        bool        is_secured    = false;
        uint32_t    n_signal_bars = 0;
        const char* name_ptr      = nullptr;
    };
}

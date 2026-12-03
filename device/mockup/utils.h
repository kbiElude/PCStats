#pragma once

#include "../ui/core/i_painter.h"

namespace PCStats::Device::Mockup::Utils
{
    void draw_button(UI::Core::IPainter&      in_painter,
                     const UI::Core::Rect&    in_rect,
                     const char*              in_label_ptr,
                     const UI::Core::FontSize in_size,
                     const uint32_t           in_fill_color,
                     const uint32_t           in_text_color);
}

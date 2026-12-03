#pragma once

#include "types.h"

namespace PCStats::Device::UI::Core
{
    // Drawing in screen coordinates. Colours are RGB888.
    class IPainter
    {
    public:
        virtual ~IPainter() = default;

        virtual void    clear_clip     () = 0;
        // The anchor is the vertical middle of the text, at the side given by the alignment.
        virtual void    draw_text      (const char*     in_text_ptr,
                                        const Point&    in_anchor,
                                        const FontSize  in_size,
                                        const TextAlign in_align,
                                        const uint32_t  in_color) = 0;
        virtual void    fill_circle    (const Point&    in_center,
                                        const int32_t   in_radius,
                                        const uint32_t  in_color) = 0;
        virtual void    fill_rect      (const Rect&     in_rect,
                                        const uint32_t  in_color) = 0;
        virtual void    fill_round_rect(const Rect&     in_rect,
                                        const int32_t   in_radius,
                                        const uint32_t  in_color) = 0;
        virtual int32_t get_text_width (const char*     in_text_ptr,
                                        const FontSize  in_size) = 0;
        // Limits all drawing to the rectangle until cleared.
        virtual void    set_clip       (const Rect&     in_rect) = 0;
    };
}

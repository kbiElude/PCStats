#pragma once

#include <cstdint>

#include "i_painter.h"

namespace PCStats::Device::UI::Core
{
    // Passes drawing on to another painter, turning everything from a line downwards into dim greys.
    class GreyscalePainter : public IPainter
    {
    public:
        GreyscalePainter(IPainter&     in_painter,
                         const int32_t in_top_y);

        void    clear_clip     ()                        override;
        void    draw_text      (const char*     in_text_ptr,
                                const Point&    in_anchor,
                                const FontSize  in_size,
                                const TextAlign in_align,
                                const uint32_t  in_color) override;
        void    fill_circle    (const Point&    in_center,
                                const int32_t   in_radius,
                                const uint32_t  in_color) override;
        void    fill_rect      (const Rect&     in_rect,
                                const uint32_t  in_color) override;
        void    fill_round_rect(const Rect&     in_rect,
                                const int32_t   in_radius,
                                const uint32_t  in_color) override;
        int32_t get_text_width (const char*     in_text_ptr,
                                const FontSize  in_size) override;
        void    set_clip       (const Rect&     in_rect) override;

    private:
        uint32_t get_shown_color(const int32_t  in_y,
                                 const uint32_t in_color) const;

        IPainter&     m_painter;
        const int32_t m_top_y;
    };
}

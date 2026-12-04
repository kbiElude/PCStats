#pragma once

#include <M5GFX.h>

#include "font_set.h"
#include "i_painter.h"

namespace PCStats::Device::UI::Core
{
    // Paints into an off-screen canvas that covers the part of the screen starting at the origin.
    class CanvasPainter : public IPainter
    {
    public:
        CanvasPainter(M5Canvas&      in_canvas,
                      const FontSet& in_font_set);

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
        void    set_origin     (const Point&    in_origin);

    private:
        void select_font(const FontSize in_size);

        M5Canvas&      m_canvas;
        const FontSet& m_font_set;
        Point          m_origin;
    };
}

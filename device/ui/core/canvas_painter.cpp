#include "canvas_painter.h"

PCStats::Device::UI::Core::CanvasPainter::CanvasPainter(M5Canvas&      in_canvas,
                                                        const FontSet& in_font_set)
    :m_canvas  (in_canvas),
     m_font_set(in_font_set)
{
}

void PCStats::Device::UI::Core::CanvasPainter::clear_clip()
{
    m_canvas.clearClipRect();
}

void PCStats::Device::UI::Core::CanvasPainter::draw_text(const char*     in_text_ptr,
                                                         const Point&    in_anchor,
                                                         const FontSize  in_size,
                                                         const TextAlign in_align,
                                                         const uint32_t  in_color)
{
    textdatum_t   datum = textdatum_t::middle_left;
    const int32_t x     = in_anchor.x - m_origin.x;
    const int32_t y     = in_anchor.y - m_origin.y;

    switch (in_align)
    {
        case TextAlign::CENTER:
        {
            datum = textdatum_t::middle_center;

            break;
        }

        case TextAlign::LEFT:
        {
            datum = textdatum_t::middle_left;

            break;
        }

        case TextAlign::RIGHT:
        {
            datum = textdatum_t::middle_right;

            break;
        }

        default:
        {
            ::abort();
        }
    }

    select_font(in_size);

    m_canvas.setTextColor(in_color);
    m_canvas.setTextDatum(datum);
    m_canvas.drawString  (in_text_ptr,
                          x,
                          y);
}

void PCStats::Device::UI::Core::CanvasPainter::fill_circle(const Point&   in_center,
                                                           const int32_t  in_radius,
                                                           const uint32_t in_color)
{
    const int32_t x = in_center.x - m_origin.x;
    const int32_t y = in_center.y - m_origin.y;

    m_canvas.fillSmoothCircle(x,
                              y,
                              in_radius,
                              in_color);
}

void PCStats::Device::UI::Core::CanvasPainter::fill_rect(const Rect&    in_rect,
                                                         const uint32_t in_color)
{
    const int32_t x = in_rect.x - m_origin.x;
    const int32_t y = in_rect.y - m_origin.y;

    m_canvas.fillRect(x,
                      y,
                      in_rect.width,
                      in_rect.height,
                      in_color);
}

void PCStats::Device::UI::Core::CanvasPainter::fill_round_rect(const Rect&    in_rect,
                                                               const int32_t  in_radius,
                                                               const uint32_t in_color)
{
    const int32_t x = in_rect.x - m_origin.x;
    const int32_t y = in_rect.y - m_origin.y;

    m_canvas.fillSmoothRoundRect(x,
                                 y,
                                 in_rect.width,
                                 in_rect.height,
                                 in_radius,
                                 in_color);
}

int32_t PCStats::Device::UI::Core::CanvasPainter::get_text_width(const char*    in_text_ptr,
                                                                 const FontSize in_size)
{
    int32_t result = 0;

    select_font(in_size);

    result = m_canvas.textWidth(in_text_ptr);

    return result;
}

void PCStats::Device::UI::Core::CanvasPainter::select_font(const FontSize in_size)
{
    const lgfx::IFont* font_ptr = m_font_set.get_font_ptr(in_size);

    m_canvas.setFont(font_ptr);
}

void PCStats::Device::UI::Core::CanvasPainter::set_clip(const Rect& in_rect)
{
    const int32_t x = in_rect.x - m_origin.x;
    const int32_t y = in_rect.y - m_origin.y;

    m_canvas.setClipRect(x,
                         y,
                         in_rect.width,
                         in_rect.height);
}

void PCStats::Device::UI::Core::CanvasPainter::set_origin(const Point& in_origin)
{
    m_origin = in_origin;
}

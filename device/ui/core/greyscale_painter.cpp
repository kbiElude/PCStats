#include "greyscale_painter.h"

PCStats::Device::UI::Core::GreyscalePainter::GreyscalePainter(IPainter&     in_painter,
                                                              const int32_t in_top_y)
    :m_painter(in_painter),
     m_top_y  (in_top_y)
{
}

void PCStats::Device::UI::Core::GreyscalePainter::clear_clip()
{
    m_painter.clear_clip();
}

void PCStats::Device::UI::Core::GreyscalePainter::draw_text(const char*     in_text_ptr,
                                                            const Point&    in_anchor,
                                                            const FontSize  in_size,
                                                            const TextAlign in_align,
                                                            const uint32_t  in_color)
{
    const uint32_t color = get_shown_color(in_anchor.y,
                                           in_color);

    m_painter.draw_text(in_text_ptr,
                        in_anchor,
                        in_size,
                        in_align,
                        color);
}

void PCStats::Device::UI::Core::GreyscalePainter::fill_circle(const Point&   in_center,
                                                              const int32_t  in_radius,
                                                              const uint32_t in_color)
{
    const uint32_t color = get_shown_color(in_center.y,
                                           in_color);

    m_painter.fill_circle(in_center,
                          in_radius,
                          color);
}

void PCStats::Device::UI::Core::GreyscalePainter::fill_rect(const Rect&    in_rect,
                                                            const uint32_t in_color)
{
    const uint32_t color = get_shown_color(in_rect.y,
                                           in_color);

    m_painter.fill_rect(in_rect,
                        color);
}

void PCStats::Device::UI::Core::GreyscalePainter::fill_round_rect(const Rect&    in_rect,
                                                                  const int32_t  in_radius,
                                                                  const uint32_t in_color)
{
    const uint32_t color = get_shown_color(in_rect.y,
                                           in_color);

    m_painter.fill_round_rect(in_rect,
                              in_radius,
                              color);
}

uint32_t PCStats::Device::UI::Core::GreyscalePainter::get_shown_color(const int32_t  in_y,
                                                                      const uint32_t in_color) const
{
    constexpr uint32_t BLUE_WEIGHT        = 29;
    constexpr uint32_t BRIGHTNESS_PERCENT = 55;
    constexpr uint32_t CHANNEL_MASK       = 0xFF;
    constexpr uint32_t GREEN_WEIGHT       = 150;
    constexpr uint32_t GREY_FACTOR        = 0x010101;
    constexpr uint32_t N_CHANNEL_BITS     = 8;
    constexpr uint32_t PERCENT            = 100;
    constexpr uint32_t RED_WEIGHT         = 77;

    uint32_t result = in_color;

    if (in_y >= m_top_y)
    {
        const uint32_t blue  = in_color                           & CHANNEL_MASK;
        const uint32_t green = (in_color >> N_CHANNEL_BITS)       & CHANNEL_MASK;
        const uint32_t red   = (in_color >> (2 * N_CHANNEL_BITS)) & CHANNEL_MASK;

        // The weights add up to 256.
        const uint32_t brightness = (red * RED_WEIGHT + green * GREEN_WEIGHT + blue * BLUE_WEIGHT) >> N_CHANNEL_BITS;

        result = (brightness * BRIGHTNESS_PERCENT / PERCENT) * GREY_FACTOR;
    }

    return result;
}

int32_t PCStats::Device::UI::Core::GreyscalePainter::get_text_width(const char*    in_text_ptr,
                                                                    const FontSize in_size)
{
    return m_painter.get_text_width(in_text_ptr,
                                    in_size);
}

void PCStats::Device::UI::Core::GreyscalePainter::set_clip(const Rect& in_rect)
{
    m_painter.set_clip(in_rect);
}

#include "bar_chart.h"

#include <algorithm>
#include <string>

#include "../core/theme.h"
#include "../core/utils.h"

PCStats::Device::UI::Widgets::BarChart::BarChart(const UI::Core::Rect& in_bounds)
    :WidgetBase(in_bounds,
                /* in_touch_padding */ 0)
{
    set_enabled(/* in_is_enabled */ false);
}

void PCStats::Device::UI::Widgets::BarChart::draw(UI::Core::IPainter& in_painter) const
{
    constexpr uint32_t MAX_PER_ROW = 40;
    constexpr int32_t  ROW_GAP     = 6;

    const uint32_t n_values = static_cast<uint32_t>(m_content.average_vec.size() );

    if (n_values > 0)
    {
        const UI::Core::Rect& bounds     = get_bounds();
        const int32_t         n_rows     = static_cast<int32_t>( (n_values + MAX_PER_ROW - 1) / MAX_PER_ROW);
        const uint32_t        n_per_row  = (n_values + n_rows - 1) / n_rows;
        const int32_t         row_height = (bounds.height - (n_rows - 1) * ROW_GAP) / n_rows;

        for (int32_t n_row = 0; n_row < n_rows; n_row++)
        {
            const UI::Core::Rect row_rect = UI::Core::Utils::make_rect(bounds.x,
                                                                       bounds.y + n_row * (row_height + ROW_GAP),
                                                                       bounds.width,
                                                                       row_height);

            draw_row(in_painter,
                     row_rect,
                     n_row * n_per_row,
                     n_per_row);
        }
    }
}

void PCStats::Device::UI::Widgets::BarChart::draw_row(UI::Core::IPainter&   in_painter,
                                                      const UI::Core::Rect& in_row_rect,
                                                      const uint32_t        in_first_value,
                                                      const uint32_t        in_n_per_row) const
{
    constexpr int32_t LABEL_HEIGHT      = 18;
    constexpr int32_t MIN_LABELLED      = 18;
    constexpr int32_t NARROW_BAR_PITCH  = 6;
    constexpr int32_t PEAK_HEIGHT       = 2;
    constexpr int32_t WIDE_BAR_PITCH    = 28;

    const int32_t n_values   = static_cast<int32_t>(m_content.average_vec.size() );
    const int32_t pitch      = std::min(in_row_rect.width / static_cast<int32_t>(in_n_per_row),
                                        WIDE_BAR_PITCH);
    const int32_t gap        = (pitch >= NARROW_BAR_PITCH) ? 2
                                                           : 1;
    const bool    has_labels = (pitch >= MIN_LABELLED);
    const int32_t bar_height = in_row_rect.height - (has_labels ? LABEL_HEIGHT : 0);
    const int32_t left_x     = in_row_rect.x + (in_row_rect.width - pitch * static_cast<int32_t>(in_n_per_row) ) / 2;

    for (int32_t n_bar = 0; n_bar < static_cast<int32_t>(in_n_per_row); n_bar++)
    {
        const int32_t n_value = static_cast<int32_t>(in_first_value) + n_bar;

        if (n_value < n_values)
        {
            const float average_share = std::clamp(m_content.average_vec[n_value] / m_content.max_value,
                                                   0.0f,
                                                   1.0f);
            const float peak_share    = std::clamp(m_content.peak_vec   [n_value] / m_content.max_value,
                                                   0.0f,
                                                   1.0f);

            const int32_t fill_height = static_cast<int32_t>(average_share * bar_height + 0.5f);
            const int32_t peak_height = static_cast<int32_t>(peak_share    * bar_height + 0.5f);
            const int32_t x           = left_x + n_bar * pitch;

            const UI::Core::Rect track_rect = UI::Core::Utils::make_rect(x,
                                                                         in_row_rect.y,
                                                                         pitch - gap,
                                                                         bar_height);
            const UI::Core::Rect fill_rect  = UI::Core::Utils::make_rect(x,
                                                                         in_row_rect.y + bar_height - fill_height,
                                                                         pitch - gap,
                                                                         fill_height);

            in_painter.fill_rect(track_rect,
                                 UI::Core::Theme::COLOR_SURFACE);

            if (fill_height > 0)
            {
                in_painter.fill_rect(fill_rect,
                                     UI::Core::Theme::COLOR_ACCENT);
            }

            if (peak_height > fill_height + PEAK_HEIGHT)
            {
                const UI::Core::Rect peak_rect = UI::Core::Utils::make_rect(x,
                                                                            in_row_rect.y + bar_height - peak_height,
                                                                            pitch - gap,
                                                                            PEAK_HEIGHT);

                in_painter.fill_rect(peak_rect,
                                     UI::Core::Theme::COLOR_ACCENT_PRESSED);
            }

            if (has_labels)
            {
                const std::string     label        = std::to_string(n_value);
                const UI::Core::Point label_anchor = UI::Core::Utils::make_point(x + (pitch - gap) / 2,
                                                                                 in_row_rect.y + bar_height + LABEL_HEIGHT / 2);

                in_painter.draw_text(label.c_str(),
                                     label_anchor,
                                     UI::Core::FontSize::SMALL,
                                     UI::Core::TextAlign::CENTER,
                                     UI::Core::Theme::COLOR_TEXT_DIM);
            }
        }
    }
}

void PCStats::Device::UI::Widgets::BarChart::on_activated()
{
    // Takes no touches.
}

void PCStats::Device::UI::Widgets::BarChart::set_content(const BarChartContent& in_content)
{
    m_content = in_content;
}

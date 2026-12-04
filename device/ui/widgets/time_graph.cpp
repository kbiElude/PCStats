#include "time_graph.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "../core/theme.h"
#include "../core/utils.h"

namespace PCStats::Device::UI::Widgets
{
    static constexpr int32_t FOOTER_HEIGHT = 18;
    static constexpr int32_t LINE_HEIGHT   = 2;
    static constexpr int32_t PLOT_MARGIN_X = 4;
}

PCStats::Device::UI::Widgets::TimeGraph::TimeGraph(const UI::Core::Rect& in_bounds,
                                                   const ActionFunc&     in_on_activated_func)
    :WidgetBase         (in_bounds,
                         /* in_touch_padding */ 0),
     m_on_activated_func(in_on_activated_func)
{
}

void PCStats::Device::UI::Widgets::TimeGraph::draw(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t SCALE_INSET_X = 4;
    constexpr int32_t SCALE_INSET_Y = 10;

    const UI::Core::Rect  plot_rect    = get_plot_rect();
    const UI::Core::Rect  middle_rect  = UI::Core::Utils::make_rect (plot_rect.x,
                                                                     plot_rect.y + plot_rect.height / 2,
                                                                     plot_rect.width,
                                                                     1);
    const UI::Core::Point scale_anchor = UI::Core::Utils::make_point(plot_rect.x + SCALE_INSET_X,
                                                                     plot_rect.y + SCALE_INSET_Y);
    const UI::Core::Point span_anchor  = UI::Core::Utils::make_point(plot_rect.x,
                                                                     plot_rect.y + plot_rect.height + FOOTER_HEIGHT / 2);

    in_painter.fill_rect(plot_rect,
                         is_pressed() ? UI::Core::Theme::COLOR_SURFACE_RAISED
                                      : UI::Core::Theme::COLOR_SURFACE);
    in_painter.fill_rect(middle_rect,
                         UI::Core::Theme::COLOR_SURFACE_RAISED);

    for (uint32_t n_channel = 0; n_channel < m_content.channel_vec.size(); n_channel++)
    {
        draw_line(in_painter,
                  n_channel,
                  (n_channel == 0) ? UI::Core::Theme::COLOR_ACCENT
                                   : UI::Core::Theme::COLOR_SECOND_SERIES);
    }

    in_painter.draw_text(m_content.scale_label.c_str(),
                         scale_anchor,
                         UI::Core::FontSize::SMALL,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT_DIM);
    in_painter.draw_text(m_content.span_label.c_str(),
                         span_anchor,
                         UI::Core::FontSize::SMALL,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT_DIM);
}

void PCStats::Device::UI::Widgets::TimeGraph::draw_line(UI::Core::IPainter& in_painter,
                                                        const uint32_t      in_channel,
                                                        const uint32_t      in_color) const
{
    const bool                is_filled = (m_content.channel_vec.size() == 1);
    const UI::Core::Rect      plot_rect = get_plot_rect();
    const std::vector<float>& value_vec = m_content.channel_vec[in_channel];
    const int32_t             n_columns = std::min(static_cast<int32_t>(value_vec.size() ),
                                                   plot_rect.width);

    // Negative: the previous column had no value.
    int32_t previous_y = -1;

    for (int32_t n_column = 0; n_column < n_columns; n_column++)
    {
        const float value  = value_vec[n_column];
        int32_t     line_y = -1;

        if (std::isnan(value) == false)
        {
            const float   share  = std::clamp(value / m_content.max_value,
                                              0.0f,
                                              1.0f);
            const int32_t travel = plot_rect.height - LINE_HEIGHT;
            const int32_t x      = plot_rect.x + n_column;

            line_y = plot_rect.y + travel - static_cast<int32_t>(share * travel + 0.5f);

            {
                const int32_t from_y   = (previous_y < 0) ? line_y
                                                          : previous_y;
                const auto    y_bounds = std::minmax(line_y,
                                                     from_y);
                const int32_t top_y    = y_bounds.first;
                const int32_t bottom_y = y_bounds.second;

                const UI::Core::Rect line_rect = UI::Core::Utils::make_rect(x,
                                                                            top_y,
                                                                            1,
                                                                            bottom_y - top_y + LINE_HEIGHT);

                if (is_filled)
                {
                    const UI::Core::Rect fill_rect = UI::Core::Utils::make_rect(x,
                                                                                line_y,
                                                                                1,
                                                                                plot_rect.y + plot_rect.height - line_y);

                    in_painter.fill_rect(fill_rect,
                                         UI::Core::Theme::COLOR_GRAPH_FILL);
                }

                in_painter.fill_rect(line_rect,
                                     in_color);
            }
        }

        previous_y = line_y;
    }
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Widgets::TimeGraph::get_plot_rect() const
{
    const UI::Core::Rect& bounds = get_bounds();

    return UI::Core::Utils::make_rect(bounds.x + PLOT_MARGIN_X,
                                      bounds.y,
                                      bounds.width - 2 * PLOT_MARGIN_X,
                                      bounds.height - FOOTER_HEIGHT);
}

void PCStats::Device::UI::Widgets::TimeGraph::on_activated()
{
    m_on_activated_func();
}

void PCStats::Device::UI::Widgets::TimeGraph::set_content(const TimeGraphContent& in_content)
{
    m_content = in_content;
}

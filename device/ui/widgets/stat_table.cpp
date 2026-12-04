#include "stat_table.h"

#include "../core/theme.h"
#include "../core/utils.h"

namespace PCStats::Device::UI::Widgets
{
    static constexpr int32_t CELL_WIDTH = 56;
    static constexpr int32_t INSET_X    = 4;
    static constexpr int32_t ROW_HEIGHT = 20;
}

PCStats::Device::UI::Widgets::StatTable::StatTable(const UI::Core::Rect& in_bounds)
    :WidgetBase(in_bounds,
                /* in_touch_padding */ 0)
{
    set_enabled(/* in_is_enabled */ false);
}

void PCStats::Device::UI::Widgets::StatTable::draw(UI::Core::IPainter& in_painter) const
{
    // The first line holds the column names.
    const int32_t n_max_rows = get_bounds().height / ROW_HEIGHT - 1;

    draw_row(in_painter,
             "",
             m_content.column_name_vec,
             0,
             UI::Core::Theme::COLOR_TEXT_DIM);

    for (int32_t n_row = 0; n_row < static_cast<int32_t>(m_content.row_vec.size() ) && n_row < n_max_rows; n_row++)
    {
        const TableRow& row = m_content.row_vec[n_row];

        draw_row(in_painter,
                 row.name,
                 row.cell_vec,
                 n_row + 1,
                 UI::Core::Theme::COLOR_TEXT);
    }
}

void PCStats::Device::UI::Widgets::StatTable::draw_row(UI::Core::IPainter&             in_painter,
                                                       const std::string&              in_name,
                                                       const std::vector<std::string>& in_cell_vec,
                                                       const int32_t                   in_n_line,
                                                       const uint32_t                  in_color) const
{
    const UI::Core::Rect& bounds   = get_bounds();
    const int32_t         center_y = bounds.y + in_n_line * ROW_HEIGHT + ROW_HEIGHT / 2;
    const int32_t         n_cells  = static_cast<int32_t>(in_cell_vec.size() );

    const int32_t         name_width  = bounds.width - n_cells * CELL_WIDTH - 2 * INSET_X;
    const UI::Core::Point name_anchor = UI::Core::Utils::make_point(bounds.x + INSET_X,
                                                                    center_y);
    const std::string     shown_name  = UI::Core::Utils::fit_text  (in_painter,
                                                                    in_name,
                                                                    UI::Core::FontSize::SMALL,
                                                                    name_width);

    in_painter.draw_text(shown_name.c_str(),
                         name_anchor,
                         UI::Core::FontSize::SMALL,
                         UI::Core::TextAlign::LEFT,
                         in_color);

    // Cells are aligned to the right edge.
    for (int32_t n_cell = 0; n_cell < n_cells; n_cell++)
    {
        const UI::Core::Point cell_anchor = UI::Core::Utils::make_point(bounds.x + bounds.width - INSET_X - (n_cells - 1 - n_cell) * CELL_WIDTH,
                                                                        center_y);

        in_painter.draw_text(in_cell_vec[n_cell].c_str(),
                             cell_anchor,
                             UI::Core::FontSize::SMALL,
                             UI::Core::TextAlign::RIGHT,
                             in_color);
    }
}

void PCStats::Device::UI::Widgets::StatTable::on_activated()
{
    // Takes no touches.
}

void PCStats::Device::UI::Widgets::StatTable::set_content(const TableContent& in_content)
{
    m_content = in_content;
}

#pragma once

#include "types.h"
#include "widget_base.h"

namespace PCStats::Device::UI::Widgets
{
    // Named rows under named columns; as many rows as fit.
    class StatTable : public WidgetBase
    {
    public:
        explicit StatTable(const UI::Core::Rect& in_bounds);

        void draw       (UI::Core::IPainter& in_painter) const override;
        void set_content(const TableContent& in_content);

    protected:
        void on_activated() override;

    private:
        void draw_row(UI::Core::IPainter&             in_painter,
                      const std::string&              in_name,
                      const std::vector<std::string>& in_cell_vec,
                      const int32_t                   in_n_line,
                      const uint32_t                  in_color) const;

        TableContent m_content;
    };
}

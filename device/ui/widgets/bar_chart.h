#pragma once

#include <cstdint>

#include "types.h"
#include "widget_base.h"

namespace PCStats::Device::UI::Widgets
{
    // One column per value, filled to the average, with a mark at the peak. Many columns take two rows.
    class BarChart : public WidgetBase
    {
    public:
        explicit BarChart(const UI::Core::Rect& in_bounds);

        void draw       (UI::Core::IPainter&    in_painter) const override;
        void set_content(const BarChartContent& in_content);

    protected:
        void on_activated() override;

    private:
        void draw_row(UI::Core::IPainter&   in_painter,
                      const UI::Core::Rect& in_row_rect,
                      const uint32_t        in_first_value,
                      const uint32_t        in_n_per_row) const;

        BarChartContent m_content;
    };
}

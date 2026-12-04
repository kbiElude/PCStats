#pragma once

#include <cstdint>

#include "types.h"
#include "widget_base.h"

namespace PCStats::Device::UI::Widgets
{
    // Lines over time, one pixel column per value: they grow from the left, and once the plot is full the newest
    // value stays at the right edge. A tap activates it.
    class TimeGraph : public WidgetBase
    {
    public:
        TimeGraph(const UI::Core::Rect& in_bounds,
                  const ActionFunc&     in_on_activated_func);

        void draw       (UI::Core::IPainter&     in_painter) const override;
        void set_content(const TimeGraphContent& in_content);

    protected:
        void on_activated() override;

    private:
        void           draw_line    (UI::Core::IPainter& in_painter,
                                     const uint32_t      in_channel,
                                     const uint32_t      in_color) const;
        UI::Core::Rect get_plot_rect()                             const;

        TimeGraphContent m_content;
        const ActionFunc m_on_activated_func;
    };
}

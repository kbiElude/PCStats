#pragma once

#include "types.h"
#include "widget_base.h"

namespace PCStats::Device::UI::Widgets
{
    class NetworkRow : public WidgetBase
    {
    public:
        NetworkRow(const int32_t            in_top_y,
                   const NetworkRowContent& in_content,
                   const ActionFunc&        in_on_activated_func);

        void draw(UI::Core::IPainter& in_painter) const override;

    protected:
        void on_activated() override;

    private:
        void draw_lock       (UI::Core::IPainter& in_painter,
                              const uint32_t      in_background_color) const;
        void draw_signal_bars(UI::Core::IPainter& in_painter) const;

        const NetworkRowContent m_content;
        const ActionFunc        m_on_activated_func;
    };
}

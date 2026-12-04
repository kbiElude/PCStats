#pragma once

#include <cstdint>
#include <string>

#include "types.h"
#include "widget_base.h"

namespace PCStats::Device::UI::Widgets
{
    // One entry of the list of stats.
    class StatListItem : public WidgetBase
    {
    public:
        StatListItem(const UI::Core::Rect& in_bounds,
                     const std::string&    in_name,
                     const ActionFunc&     in_on_activated_func);

        void draw        (UI::Core::IPainter& in_painter)     const override;
        void set_selected(const bool          in_is_selected);

    protected:
        void on_activated() override;

    private:
        bool              m_is_selected       = false;
        const std::string m_name;
        const ActionFunc  m_on_activated_func;
    };
}

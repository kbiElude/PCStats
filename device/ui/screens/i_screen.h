#pragma once

#include "../core/dirty_region_list.h"
#include "../core/i_painter.h"
#include "../core/types.h"

namespace PCStats::Device::UI::Screens
{
    class IScreen
    {
    public:
        virtual ~IScreen() = default;

        // Adds the areas that changed other than by touch, and forgets them.
        virtual void collect_changes(UI::Core::DirtyRegionList* inout_dirty_ptr)  = 0;
        // Called once per strip of a frame, so it must paint the same thing every time.
        virtual void draw           (UI::Core::IPainter&        in_painter) const = 0;
        virtual void on_enter       ()                                            = 0;
        // Adds the areas whose appearance the touch changed.
        virtual void on_touch(const UI::Core::TouchEvent& in_event,
                              UI::Core::DirtyRegionList*  inout_dirty_ptr) = 0;
    };
}

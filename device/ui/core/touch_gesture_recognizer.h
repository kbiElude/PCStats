#pragma once

#include "types.h"

namespace PCStats::Device::UI::Core
{
    // Turns sampled touch state into press, move and release events.
    class TouchGestureRecognizer
    {
    public:
        // True if the sample produced an event. A release reports the last touched position.
        bool update(const bool   in_is_touched,
                    const Point& in_position,
                    TouchEvent*  out_event_ptr);

    private:
        bool  m_is_touched = false;
        Point m_last_position;
    };
}

#pragma once

#include "../core/i_painter.h"

namespace PCStats::Device::UI::Screens
{
    class IScreen
    {
    public:
        virtual ~IScreen() = default;

        // Called once per strip of a frame, so it must paint the same thing every time.
        virtual void draw(UI::Core::IPainter& in_painter) const = 0;
    };
}

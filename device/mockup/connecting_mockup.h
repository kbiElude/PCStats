#pragma once

#include "../ui/screens/i_screen.h"

namespace PCStats::Device::Mockup
{
    class ConnectingMockup : public UI::Screens::IScreen
    {
    public:
        void draw(UI::Core::IPainter& in_painter) const override;
    };
}

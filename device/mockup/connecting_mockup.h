#pragma once

#include <memory>

#include "../ui/screens/screen_base.h"
#include "../ui/widgets/button.h"

namespace PCStats::Device::Mockup
{
    class ConnectingMockup : public UI::Screens::ScreenBase
    {
    public:
        explicit ConnectingMockup(const UI::Widgets::ActionFunc& in_on_cancel_func);

    protected:
        void draw_content(UI::Core::IPainter& in_painter) const override;

    private:
        std::unique_ptr<UI::Widgets::Button> m_cancel_button_ptr;
    };
}

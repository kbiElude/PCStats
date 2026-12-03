#pragma once

#include <memory>

#include "../ui/screens/screen_base.h"
#include "../ui/widgets/button.h"

namespace PCStats::Device::Mockup
{
    class ConnectionResultMockup : public UI::Screens::ScreenBase
    {
    public:
        // The retry action is only used by the failure variant.
        ConnectionResultMockup(const bool                     in_is_success,
                               const UI::Widgets::ActionFunc& in_on_change_network_func,
                               const UI::Widgets::ActionFunc& in_on_retry_func);

    protected:
        void draw_content(UI::Core::IPainter& in_painter) const override;

    private:
        void draw_details(UI::Core::IPainter& in_painter) const;

        static void draw_detail(UI::Core::IPainter& in_painter,
                                const char*         in_label_ptr,
                                const char*         in_value_ptr,
                                const int32_t       in_center_y);

        std::unique_ptr<UI::Widgets::Button> m_change_button_ptr;
        const bool                           m_is_success;
        std::unique_ptr<UI::Widgets::Button> m_retry_button_ptr;
    };
}

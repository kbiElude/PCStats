#pragma once

#include "../ui/screens/i_screen.h"

namespace PCStats::Device::Mockup
{
    class ConnectionResultMockup : public UI::Screens::IScreen
    {
    public:
        explicit ConnectionResultMockup(const bool in_is_success);

        void draw(UI::Core::IPainter& in_painter) const override;

    private:
        void draw_buttons(UI::Core::IPainter& in_painter) const;
        void draw_details(UI::Core::IPainter& in_painter) const;

        static void draw_detail(UI::Core::IPainter& in_painter,
                                const char*         in_label_ptr,
                                const char*         in_value_ptr,
                                const int32_t       in_center_y);

        const bool m_is_success;
    };
}

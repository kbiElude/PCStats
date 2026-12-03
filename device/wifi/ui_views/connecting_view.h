#pragma once

#include <cstdint>
#include <string>

#include "../../ui/screens/screen_base.h"
#include "../../ui/widgets/button.h"
#include "i_connecting_view_listener.h"

namespace PCStats::Device::Wifi::UIViews
{
    // Draws the progress of a connection and reports what the user asks for.
    class ConnectingView : public UI::Screens::ScreenBase
    {
    public:
        explicit ConnectingView(IConnectingViewListener& in_listener);

        void show_network_name(const std::string& in_name);
        void show_progress    (const uint32_t     in_elapsed_ms,
                               const uint32_t     in_time_limit_ms);

    protected:
        void draw_content(UI::Core::IPainter& in_painter) const override;

    private:
        static UI::Core::Rect make_progress_rect();

        UI::Widgets::Button      m_cancel_button;
        int32_t                  m_filled_width  = 0;
        IConnectingViewListener& m_listener;
        std::string              m_network_name;
        uint32_t                 m_n_elapsed_s   = 0;
        uint32_t                 m_n_limit_s     = 0;
    };
}

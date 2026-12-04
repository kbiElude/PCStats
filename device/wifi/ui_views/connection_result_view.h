#pragma once

#include <cstdint>
#include <string>

#include "../../ui/screens/screen_base.h"
#include "../../ui/widgets/button.h"
#include "../types.h"
#include "i_connection_result_view_listener.h"

namespace PCStats::Device::Wifi::UIViews
{
    // Draws how a connection ended or how its link is doing, and reports what the user asks for.
    class ConnectionResultView : public UI::Screens::ScreenBase
    {
    public:
        explicit ConnectionResultView(IConnectionResultViewListener& in_listener);

        void show_failure  (const std::string&            in_network_name,
                            const Wifi::WifiFailureReason in_reason,
                            const bool                    in_offers_password_edit);
        void show_link_lost(const std::string&            in_network_name);
        void show_success  (const std::string&            in_network_name,
                            const std::string&            in_ip_address,
                            const int32_t                 in_rssi_dbm);

    protected:
        void draw_content(UI::Core::IPainter& in_painter) const override;

    private:
        void draw_failure_details(UI::Core::IPainter& in_painter) const;
        void draw_success_details(UI::Core::IPainter& in_painter) const;
        void invalidate_screen   ();

        static void        draw_detail    (UI::Core::IPainter&           in_painter,
                                           const char*                   in_label_ptr,
                                           const std::string&            in_value,
                                           const int32_t                 in_center_y);
        static const char* get_reason_text(const Wifi::WifiFailureReason in_reason);

        UI::Widgets::Button            m_change_button;
        UI::Widgets::Button            m_done_button;
        std::string                    m_ip_address;
        bool                           m_is_link_lost       = false;
        bool                           m_is_success         = false;
        IConnectionResultViewListener& m_listener;
        std::string                    m_network_name;
        Wifi::WifiFailureReason        m_reason             = Wifi::WifiFailureReason::OTHER;
        UI::Widgets::Button            m_remedy_button;
        int32_t                        m_rssi_dbm           = 0;
    };
}

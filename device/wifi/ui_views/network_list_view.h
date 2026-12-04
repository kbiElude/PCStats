#pragma once

#include "../types.h"
#include "../../ui/screens/screen_base.h"
#include "../../ui/widgets/button.h"
#include "../../ui/widgets/scroll_list.h"
#include "i_network_list_view_listener.h"

namespace PCStats::Device::Wifi::UIViews
{
    // Draws the network list window and reports what the user asks for.
    class NetworkListView : public UI::Screens::ScreenBase
    {
    public:
        explicit NetworkListView(INetworkListViewListener& in_listener);

        void show_back_button (const bool                  in_is_shown);
        void show_networks    (const Wifi::WifiNetworkVec& in_network_vec);
        void show_scan_failure();
        void show_scanning    ();

    protected:
        void draw_content(UI::Core::IPainter& in_painter) const override;

    private:
        // The message, if any, takes the place of the list.
        void show_message(const char* in_message_ptr);

        static uint32_t       get_n_signal_bars(const int32_t in_rssi_dbm);
        static UI::Core::Rect make_list_rect   ();

        UI::Widgets::Button       m_back_button;
        UI::Widgets::ScrollList   m_list;
        INetworkListViewListener& m_listener;
        const char*               m_message_ptr   = nullptr;
        UI::Widgets::Button       m_rescan_button;
    };
}

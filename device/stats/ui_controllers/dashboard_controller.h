#pragma once

#include <cstdint>
#include <vector>

#include "../../app/i_window_controller.h"
#include "../../app/screen_state_manager.h"
#include "../../ui/widgets/types.h"
#include "../../wifi/network_state_manager.h"
#include "../frame_pacer.h"
#include "../host_data_manager.h"
#include "../stats_settings.h"
#include "../types.h"
#include "../ui_views/dashboard_view.h"
#include "../ui_views/i_dashboard_view_listener.h"

namespace PCStats::Device::Stats::UIControllers
{
    // Drives the dashboard: passes the user's choices on and feeds the view from the host data at the frame rate.
    class DashboardController : public App::IWindowController,
                                public UIViews::IDashboardViewListener
    {
    public:
        DashboardController(Stats::HostDataManager&          in_data_manager,
                            const Wifi::NetworkStateManager& in_network_state_manager,
                            App::ScreenStateManager&         in_screen_state_manager,
                            const Stats::StatsSettings&      in_settings,
                            const UI::Widgets::ActionFunc&   in_on_wifi_func);

        UI::Screens::IScreen& get_screen       ()                             override;
        void                  on_enter         ()                             override;
        void                  on_graph_tapped  ()                             override;
        void                  on_host_selected (const uint32_t in_host_index) override;
        void                  on_stat_selected (const uint32_t in_stat_index) override;
        void                  on_wifi_requested()                             override;
        void                  tick             (const uint32_t in_now_ms)     override;

    private:
        void on_selection_changed();
        void show_bars           (const Protocol::StatDescriptor& in_stat);
        void show_content        ();
        void show_graph          (const Protocol::StatDescriptor& in_stat);
        void show_layout         ();
        void show_notice         (const bool                      in_is_host_stale);
        void show_table          (const Protocol::StatDescriptor& in_stat);

        Stats::HostDataManager&          m_data_manager;
        bool                             m_is_layout_stale  = true;
        const Wifi::NetworkStateManager& m_network_state_manager;
        const UI::Widgets::ActionFunc    m_on_wifi_func;
        Stats::FramePacer                m_pacer;
        App::ScreenStateManager&         m_screen_state_manager;
        const Stats::StatsSettings&      m_settings;
        // What the tabs and the list show, so that a tap means what was seen.
        std::vector<uint32_t>            m_shown_host_id_vec;
        bool                             m_shown_is_link_up = false;
        uint32_t                         m_shown_revision   = 0;
        uint32_t                         m_shown_serial     = 0;
        std::vector<uint32_t>            m_shown_stat_id_vec;
        UIViews::DashboardView           m_view;
    };
}

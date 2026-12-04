#pragma once

#include <cstdint>

#include "../../app/i_window_controller.h"
#include "../../ui/widgets/types.h"
#include "../frame_pacer.h"
#include "../host_registry.h"
#include "../i_stats_source.h"
#include "../sample_aggregator.h"
#include "../stats_settings.h"
#include "../types.h"
#include "../ui_views/dashboard_view.h"
#include "../ui_views/i_dashboard_view_listener.h"

namespace PCStats::Device::Stats::UIControllers
{
    // Drives the dashboard: collects what the PCs send, holds the selection and feeds the view at the frame rate.
    class DashboardController : public App::IWindowController,
                                public UIViews::IDashboardViewListener
    {
    public:
        DashboardController(Stats::IStatsSource&           in_source,
                            const UI::Widgets::ActionFunc& in_on_wifi_func);

        // Takes in what arrived; to be called also while another window is open.
        void                  collect          (const uint32_t in_now_ms);
        UI::Screens::IScreen& get_screen       ()                             override;
        void                  on_enter         ()                             override;
        void                  on_graph_tapped  ()                             override;
        void                  on_host_selected (const uint32_t in_host_index) override;
        void                  on_stat_selected (const uint32_t in_stat_index) override;
        void                  on_wifi_requested()                             override;
        void                  tick             (const uint32_t in_now_ms)     override;

    private:
        const Stats::StatDescriptor* find_selected_stat_ptr() const;
        void                         keep_selection_valid  ();
        void                         select                (const uint32_t               in_host_id,
                                                            const uint32_t               in_stat_id);
        void                         show_bars             (const Stats::StatDescriptor& in_stat);
        void                         show_content          ();
        void                         show_graph            (const Stats::StatDescriptor& in_stat);
        void                         show_layout           ();
        void                         show_table            (const Stats::StatDescriptor& in_stat);

        Stats::SampleAggregator       m_aggregator;
        Stats::GraphSpan              m_graph_span      = Stats::GraphSpan::ONE_MINUTE;
        bool                          m_has_new_data    = false;
        uint32_t                      m_host_id         = 0;
        bool                          m_is_layout_stale = true;
        const UI::Widgets::ActionFunc m_on_wifi_func;
        Stats::FramePacer             m_pacer;
        Stats::HostRegistry           m_registry;
        Stats::StatsSettings          m_settings;
        uint32_t                      m_shown_revision  = 0;
        Stats::IStatsSource&          m_source;
        uint32_t                      m_stat_id         = 0;
        UIViews::DashboardView        m_view;
    };
}

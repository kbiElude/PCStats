#pragma once

#include <cstdint>
#include <vector>

#include "../../ui/screens/screen_base.h"
#include "../../ui/widgets/bar_chart.h"
#include "../../ui/widgets/button.h"
#include "../../ui/widgets/scroll_list.h"
#include "../../ui/widgets/stat_list_item.h"
#include "../../ui/widgets/stat_table.h"
#include "../../ui/widgets/tab_strip.h"
#include "../../ui/widgets/time_graph.h"
#include "../types.h"
#include "i_dashboard_view_listener.h"
#include "types.h"

namespace PCStats::Device::Stats::UIViews
{
    // Draws the dashboard: a tab per PC, its stats on the left and the chosen one beside them.
    class DashboardView : public UI::Screens::ScreenBase
    {
    public:
        // The width of the graph, in values.
        static constexpr uint32_t N_GRAPH_COLUMNS = 220;

        explicit DashboardView(IDashboardViewListener& in_listener);

        void draw               (UI::Core::IPainter&                  in_painter) const override;
        void show_bars          (const UI::Widgets::BarChartContent&  in_content);
        // A link is missing: everything under the tabs is greyed out, and a notice says which.
        void show_disconnected  (const LinkNotice                     in_notice);
        void show_frame_rate    (const uint32_t                       in_rate_hz);
        void show_graph         (const UI::Widgets::TimeGraphContent& in_content);
        void show_header        (const HeaderEntryVec&                in_entry_vec);
        // Without a PC to show.
        void show_searching     ();
        void show_stat_names    (const Protocol::StringVec&           in_name_vec);
        void show_stat_selection(const uint32_t                       in_stat_index);
        void show_table         (const UI::Widgets::TableContent&     in_content);
        void show_tabs          (const UI::Widgets::TabContentVec&    in_tab_vec);

    protected:
        void draw_content(UI::Core::IPainter& in_painter) const override;

    private:
        void        draw_disconnected_notice(UI::Core::IPainter&            in_painter) const;
        const char* get_notice_text_ptr     ()                                          const;
        void        show_only               (const UI::Widgets::WidgetBase* in_widget_ptr);

        static UI::Core::Rect make_body_rect   ();
        static UI::Core::Rect make_content_rect();
        static UI::Core::Rect make_footer_rect ();
        static UI::Core::Rect make_tab_rect    ();
        static UI::Core::Rect make_table_rect  ();

        UI::Widgets::BarChart                   m_bar_chart;
        uint32_t                                m_frame_rate_hz   = 0;
        HeaderEntryVec                          m_header_entry_vec;
        bool                                    m_is_searching    = true;
        std::vector<UI::Widgets::StatListItem*> m_item_ptr_vec;
        LinkNotice                              m_link_notice     = LinkNotice::NONE;
        IDashboardViewListener&                 m_listener;
        Protocol::StringVec                     m_stat_name_vec;
        UI::Widgets::ScrollList                 m_stat_list;
        UI::Widgets::StatTable                  m_stat_table;
        UI::Widgets::TabStrip                   m_tab_strip;
        UI::Widgets::TimeGraph                  m_time_graph;
        UI::Widgets::Button                     m_wifi_button;
    };
}

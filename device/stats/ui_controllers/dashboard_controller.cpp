#include "dashboard_controller.h"

#include <cmath>
#include <cstdlib>

#include "../../ui/core/theme.h"
#include "../utils.h"

PCStats::Device::Stats::UIControllers::DashboardController::DashboardController(Stats::HostDataManager&          in_data_manager,
                                                                                const Wifi::NetworkStateManager& in_network_state_manager,
                                                                                App::ScreenStateManager&         in_screen_state_manager,
                                                                                const Stats::StatsSettings&      in_settings,
                                                                                const UI::Widgets::ActionFunc&   in_on_wifi_func)
    :m_data_manager         (in_data_manager),
     m_network_state_manager(in_network_state_manager),
     m_on_wifi_func         (in_on_wifi_func),
     m_screen_state_manager (in_screen_state_manager),
     m_settings             (in_settings),
     m_view                 (*this)
{
}

PCStats::Device::UI::Screens::IScreen& PCStats::Device::Stats::UIControllers::DashboardController::get_screen()
{
    return m_view;
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_enter()
{
    const uint32_t draw_rate_hz = m_settings.get_draw_rate_hz();

    m_pacer.set_rate(draw_rate_hz);

    on_selection_changed();
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_graph_tapped()
{
    m_screen_state_manager.cycle_graph_span();

    m_is_layout_stale = true;
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_host_selected(const uint32_t in_host_index)
{
    if (in_host_index < m_shown_host_id_vec.size() )
    {
        m_screen_state_manager.select_host(m_shown_host_id_vec[in_host_index]);

        on_selection_changed();
    }
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_selection_changed()
{
    Protocol::ValueVec average_vec;
    Protocol::ValueVec peak_vec;

    const uint32_t host_id = m_screen_state_manager.get_host_id();
    const uint32_t stat_id = m_screen_state_manager.get_stat_id();

    m_data_manager.pin_host(host_id);

    // What gathered while nobody looked is not a frame.
    m_data_manager.read_and_reset_frame(host_id,
                                        stat_id,
                                        &average_vec,
                                        &peak_vec);

    m_is_layout_stale = true;
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_stat_selected(const uint32_t in_stat_index)
{
    if (in_stat_index < m_shown_stat_id_vec.size() )
    {
        m_screen_state_manager.select_stat(m_shown_stat_id_vec[in_stat_index]);

        on_selection_changed();
    }
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_wifi_requested()
{
    m_on_wifi_func();
}

void PCStats::Device::Stats::UIControllers::DashboardController::show_bars(const Protocol::StatDescriptor& in_stat)
{
    UI::Widgets::BarChartContent content;
    UIViews::HeaderEntry         entry;
    float                        sum     = 0.0f;

    const uint32_t host_id = m_screen_state_manager.get_host_id();

    const bool has_frame = m_data_manager.read_and_reset_frame(host_id,
                                                               in_stat.id,
                                                               &content.average_vec,
                                                               &content.peak_vec);

    if (has_frame == false)
    {
        Protocol::StatSample latest;

        const bool has_latest = m_data_manager.get_latest(host_id,
                                                          in_stat.id,
                                                          &latest);

        if (has_latest)
        {
            content.average_vec = latest.value_vec;
            content.peak_vec    = latest.value_vec;
        }
    }

    content.max_value = (in_stat.max_value > 0.0f) ? in_stat.max_value
                                                   : 1.0f;

    for (const float average : content.average_vec)
    {
        sum += average;
    }

    entry.color = UI::Core::Theme::COLOR_TEXT;

    if (content.average_vec.empty() == false)
    {
        const float mean = sum / static_cast<float>(content.average_vec.size() );

        entry.text = "avg " +
                     Stats::Utils::format_value(mean,
                                                in_stat.unit);
    }

    m_view.show_header({entry});
    m_view.show_bars  (content);
}

void PCStats::Device::Stats::UIControllers::DashboardController::show_content()
{
    Stats::HostRecord               record;
    const uint32_t                  stat_id  = m_screen_state_manager.get_stat_id();
    const Protocol::StatDescriptor* stat_ptr = nullptr;

    const uint32_t host_id  = m_screen_state_manager.get_host_id();
    const bool     has_host = m_data_manager.get_host(host_id,
                                                      &record);

    if (has_host)
    {
        for (const Protocol::StatDescriptor& stat : record.descriptor.stat_vec)
        {
            if (stat.id == stat_id)
            {
                stat_ptr = &stat;
            }
        }
    }

    if (stat_ptr != nullptr)
    {
        switch (stat_ptr->kind)
        {
            case Protocol::StatKind::BARS:
            {
                show_bars(*stat_ptr);

                break;
            }

            case Protocol::StatKind::GRAPH:
            {
                show_graph(*stat_ptr);

                break;
            }

            case Protocol::StatKind::TABLE:
            {
                show_table(*stat_ptr);

                break;
            }

            default:
            {
                ::abort();
            }
        }
    }
}

void PCStats::Device::Stats::UIControllers::DashboardController::show_graph(const Protocol::StatDescriptor& in_stat)
{
    UI::Widgets::TimeGraphContent content;
    UIViews::HeaderEntryVec       entry_vec;
    Protocol::StatSample          latest;
    float                         visible_peak = 0.0f;

    const uint32_t         host_id = m_screen_state_manager.get_host_id();
    const Stats::GraphSpan span    = m_screen_state_manager.get_graph_span();

    const bool has_latest = m_data_manager.get_latest(host_id,
                                                      in_stat.id,
                                                      &latest);

    m_data_manager.get_graph(host_id,
                             in_stat.id,
                             span,
                             &content.channel_vec);

    for (const Protocol::ValueVec& value_vec : content.channel_vec)
    {
        for (const float value : value_vec)
        {
            visible_peak = std::fmax(visible_peak,
                                     value);
        }
    }

    content.max_value  = (in_stat.max_value > 0.0f) ? in_stat.max_value
                                                    : Stats::Utils::get_nice_ceiling(visible_peak);
    content.span_label = Stats::Utils::get_span_label(span);

    content.scale_label = Stats::Utils::format_value(content.max_value,
                                                     in_stat.unit);

    if (has_latest)
    {
        const bool is_single = (latest.value_vec.size() == 1);

        for (size_t n_channel = 0; n_channel < latest.value_vec.size(); n_channel++)
        {
            const std::string value_text = Stats::Utils::format_value(latest.value_vec[n_channel],
                                                                      in_stat.unit);

            UIViews::HeaderEntry entry;

            entry.color = (n_channel == 0) ? UI::Core::Theme::COLOR_ACCENT
                                           : UI::Core::Theme::COLOR_SECOND_SERIES;
            entry.text  = value_text;

            if (is_single)
            {
                entry.color = UI::Core::Theme::COLOR_TEXT;

                // An amount reads best against its limit.
                if (in_stat.max_value > 0.0f &&
                    in_stat.unit      != "%")
                {
                    entry.text += " of " +
                                  content.scale_label;
                }
            }
            else
            if (n_channel < in_stat.channel_name_vec.size() )
            {
                entry.text = in_stat.channel_name_vec[n_channel] +
                             " "                                 +
                             value_text;
            }

            entry_vec.push_back(entry);
        }
    }

    m_view.show_header(entry_vec);
    m_view.show_graph (content);
}

void PCStats::Device::Stats::UIControllers::DashboardController::show_layout()
{
    const uint32_t             host_id  = m_screen_state_manager.get_host_id();
    const Stats::HostRecordVec host_vec = m_data_manager.get_hosts();
    const uint32_t             stat_id  = m_screen_state_manager.get_stat_id();

    const Stats::HostRecord*   record_ptr = nullptr;
    UI::Widgets::TabContentVec tab_vec;

    m_shown_host_id_vec.clear();
    m_shown_stat_id_vec.clear();

    for (const Stats::HostRecord& record : host_vec)
    {
        UI::Widgets::TabContent tab;

        tab.is_selected = (record.descriptor.id == host_id);
        tab.is_stale    = record.is_stale;
        tab.label       = record.descriptor.name;

        if (tab.is_selected)
        {
            record_ptr = &record;
        }

        m_shown_host_id_vec.push_back(record.descriptor.id);
        tab_vec.push_back            (tab);
    }

    m_view.show_tabs(tab_vec);

    if (record_ptr == nullptr)
    {
        m_view.show_searching();
        show_notice          (/* in_is_host_stale */ false);
    }
    else
    {
        Protocol::StringVec name_vec;
        uint32_t            selected_index = 0;

        for (const Protocol::StatDescriptor& stat : record_ptr->descriptor.stat_vec)
        {
            if (stat.id == stat_id)
            {
                selected_index = static_cast<uint32_t>(name_vec.size() );
            }

            m_shown_stat_id_vec.push_back(stat.id);
            name_vec.push_back           (stat.name);
        }

        m_view.show_stat_names    (name_vec);
        m_view.show_stat_selection(selected_index);
        show_notice               (record_ptr->is_stale);
    }
}

void PCStats::Device::Stats::UIControllers::DashboardController::show_notice(const bool in_is_host_stale)
{
    UIViews::LinkNotice notice = UIViews::LinkNotice::NONE;

    // Without the network no PC can be heard, so that is what gets said.
    m_shown_is_link_up = m_network_state_manager.is_connected();

    if (m_shown_is_link_up == false)
    {
        notice = UIViews::LinkNotice::WIFI_DISCONNECTED;
    }
    else
    if (in_is_host_stale)
    {
        notice = UIViews::LinkNotice::PC_DISCONNECTED;
    }

    m_view.show_disconnected(notice);
}

void PCStats::Device::Stats::UIControllers::DashboardController::show_table(const Protocol::StatDescriptor& in_stat)
{
    Protocol::StatSample latest;

    const uint32_t host_id    = m_screen_state_manager.get_host_id();
    const size_t   n_columns  = in_stat.channel_name_vec.size();
    const bool     has_latest = m_data_manager.get_latest(host_id,
                                                          in_stat.id,
                                                          &latest);

    UI::Widgets::TableContent content;

    content.column_name_vec = in_stat.channel_name_vec;

    if (has_latest)
    {
        for (size_t n_row = 0; n_row < latest.row_name_vec.size(); n_row++)
        {
            UI::Widgets::TableRow row;

            row.name = latest.row_name_vec[n_row];

            for (size_t n_column = 0; n_column < n_columns; n_column++)
            {
                const size_t n_value = n_row * n_columns + n_column;

                if (n_value < latest.value_vec.size() )
                {
                    const std::string cell = Stats::Utils::format_value(latest.value_vec[n_value],
                                                                        "");

                    row.cell_vec.push_back(cell);
                }
            }

            content.row_vec.push_back(row);
        }
    }

    m_view.show_header({});
    m_view.show_table (content);
}

void PCStats::Device::Stats::UIControllers::DashboardController::tick(const uint32_t in_now_ms)
{
    const bool is_frame_due = m_pacer.is_frame_due(in_now_ms);
    const bool is_link_up   = m_network_state_manager.is_connected();

    if (is_link_up != m_shown_is_link_up)
    {
        m_is_layout_stale = true;
    }

    // A touch or a change of the network link is answered at once; data waits for its frame.
    if (m_is_layout_stale ||
        is_frame_due)
    {
        // Read before the data it stands for: a change made meanwhile is then picked up by the next frame.
        const uint32_t             revision = m_data_manager.get_revision();
        const Stats::HostRecordVec host_vec = m_data_manager.get_hosts();

        const bool is_moved = m_screen_state_manager.keep_valid(host_vec);

        if (is_moved)
        {
            on_selection_changed();
        }

        {
            const uint32_t host_id = m_screen_state_manager.get_host_id();
            const uint32_t stat_id = m_screen_state_manager.get_stat_id();
            const uint32_t serial  = m_data_manager.get_data_serial(host_id,
                                                                    stat_id);

            if (m_is_layout_stale            ||
                revision != m_shown_revision)
            {
                show_layout ();
                show_content();

                m_is_layout_stale = false;
                m_shown_revision  = revision;
                m_shown_serial    = serial;
            }
            else
            if (serial != m_shown_serial)
            {
                show_content();

                m_shown_serial = serial;
            }
        }

        {
            const uint32_t achieved_rate_hz = m_pacer.get_achieved_rate_hz();

            m_view.show_frame_rate(achieved_rate_hz);
        }
    }
}

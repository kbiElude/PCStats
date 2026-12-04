#include "dashboard_controller.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "../../ui/core/theme.h"
#include "../utils.h"

PCStats::Device::Stats::UIControllers::DashboardController::DashboardController(Stats::IStatsSource&           in_source,
                                                                                const UI::Widgets::ActionFunc& in_on_wifi_func)
    :m_on_wifi_func(in_on_wifi_func),
     m_source      (in_source),
     m_view        (*this)
{
    const uint32_t draw_rate_hz   = m_settings.get_draw_rate_hz  ();
    const uint32_t sample_rate_hz = m_settings.get_sample_rate_hz();

    m_pacer.set_rate        (draw_rate_hz);
    m_source.set_sample_rate(sample_rate_hz);
}

void PCStats::Device::Stats::UIControllers::DashboardController::collect(const uint32_t in_now_ms)
{
    Stats::StatsUpdate update;

    m_source.poll     (in_now_ms,
                       &update);
    m_registry.apply  (update,
                       in_now_ms);
    m_registry.refresh(in_now_ms,
                       m_host_id);

    for (const Stats::StatSample& sample : update.sample_vec)
    {
        if (sample.host_id == m_host_id &&
            sample.stat_id == m_stat_id)
        {
            m_aggregator.add(sample.value_vec);

            m_has_new_data = true;
        }
    }
}

const PCStats::Device::Stats::StatDescriptor* PCStats::Device::Stats::UIControllers::DashboardController::find_selected_stat_ptr() const
{
    const Stats::HostRecord*     record_ptr = m_registry.find_host_ptr(m_host_id);
    const Stats::StatDescriptor* result_ptr = nullptr;

    if (record_ptr != nullptr)
    {
        for (const Stats::StatDescriptor& stat : record_ptr->descriptor.stat_vec)
        {
            if (stat.id == m_stat_id)
            {
                result_ptr = &stat;
            }
        }
    }

    return result_ptr;
}

PCStats::Device::UI::Screens::IScreen& PCStats::Device::Stats::UIControllers::DashboardController::get_screen()
{
    return m_view;
}

void PCStats::Device::Stats::UIControllers::DashboardController::keep_selection_valid()
{
    const Stats::HostRecordVec& host_vec = m_registry.get_hosts();

    uint32_t                 host_id    = m_host_id;
    const Stats::HostRecord* record_ptr = m_registry.find_host_ptr(host_id);

    if (record_ptr == nullptr)
    {
        host_id    = host_vec.empty() ? 0
                                      : host_vec.front().descriptor.id;
        record_ptr = m_registry.find_host_ptr(host_id);
    }

    {
        uint32_t stat_id = m_stat_id;

        if (record_ptr != nullptr)
        {
            const Stats::StatDescriptorVec& stat_vec = record_ptr->descriptor.stat_vec;

            const auto is_selected_func = [stat_id](const Stats::StatDescriptor& in_stat)
            {
                return in_stat.id == stat_id;
            };

            const bool is_offered = std::any_of(stat_vec.begin(),
                                                stat_vec.end  (),
                                                is_selected_func);

            if (is_offered         == false &&
                stat_vec.empty()   == false)
            {
                stat_id = stat_vec.front().id;
            }
        }

        if (host_id != m_host_id ||
            stat_id != m_stat_id)
        {
            select(host_id,
                   stat_id);
        }
    }
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_enter()
{
    m_is_layout_stale = true;

    m_aggregator.reset();
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_graph_tapped()
{
    const uint32_t next_span = (static_cast<uint32_t>(m_graph_span) + 1) % Stats::SeriesHistory::N_SPANS;

    m_graph_span      = static_cast<Stats::GraphSpan>(next_span);
    m_is_layout_stale = true;
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_host_selected(const uint32_t in_host_index)
{
    const Stats::HostRecordVec& host_vec = m_registry.get_hosts();

    if (in_host_index < host_vec.size() )
    {
        // The same stat is kept, if the other PC offers it.
        select(host_vec[in_host_index].descriptor.id,
               m_stat_id);
    }
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_stat_selected(const uint32_t in_stat_index)
{
    const Stats::HostRecord* record_ptr = m_registry.find_host_ptr(m_host_id);

    if (record_ptr    != nullptr &&
        in_stat_index <  record_ptr->descriptor.stat_vec.size() )
    {
        select(m_host_id,
               record_ptr->descriptor.stat_vec[in_stat_index].id);
    }
}

void PCStats::Device::Stats::UIControllers::DashboardController::on_wifi_requested()
{
    m_on_wifi_func();
}

void PCStats::Device::Stats::UIControllers::DashboardController::select(const uint32_t in_host_id,
                                                                        const uint32_t in_stat_id)
{
    m_host_id         = in_host_id;
    m_is_layout_stale = true;
    m_stat_id         = in_stat_id;

    m_aggregator.reset();
}

void PCStats::Device::Stats::UIControllers::DashboardController::show_bars(const Stats::StatDescriptor& in_stat)
{
    UI::Widgets::BarChartContent content;
    UIViews::HeaderEntry         entry;
    float                        sum     = 0.0f;

    const bool has_aggregate = m_aggregator.take(&content.average_vec,
                                                 &content.peak_vec);

    if (has_aggregate == false)
    {
        const Stats::StatSample* latest_ptr = m_registry.find_latest_ptr(m_host_id,
                                                                         m_stat_id);

        if (latest_ptr != nullptr)
        {
            content.average_vec = latest_ptr->value_vec;
            content.peak_vec    = latest_ptr->value_vec;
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
    const Stats::StatDescriptor* stat_ptr = find_selected_stat_ptr();

    if (stat_ptr != nullptr)
    {
        switch (stat_ptr->kind)
        {
            case Stats::StatKind::BARS:
            {
                show_bars(*stat_ptr);

                break;
            }

            case Stats::StatKind::GRAPH:
            {
                show_graph(*stat_ptr);

                break;
            }

            case Stats::StatKind::TABLE:
            {
                show_table(*stat_ptr);

                break;
            }

            default:
            {
                abort();
            }
        }
    }
}

void PCStats::Device::Stats::UIControllers::DashboardController::show_graph(const Stats::StatDescriptor& in_stat)
{
    const Stats::SeriesHistory* history_ptr = m_registry.find_history_ptr(m_host_id,
                                                                          m_stat_id);
    const Stats::StatSample*    latest_ptr  = m_registry.find_latest_ptr (m_host_id,
                                                                          m_stat_id);

    UI::Widgets::TimeGraphContent content;
    UIViews::HeaderEntryVec       entry_vec;
    float                         visible_peak = 0.0f;

    if (history_ptr != nullptr)
    {
        const uint32_t n_columns = history_ptr->get_n_columns(m_graph_span);

        for (uint32_t n_channel = 0; n_channel < history_ptr->get_n_channels(); n_channel++)
        {
            std::vector<float> value_vec(n_columns);

            for (uint32_t n_column = 0; n_column < n_columns; n_column++)
            {
                value_vec[n_column] = history_ptr->get_value(m_graph_span,
                                                             n_column,
                                                             n_channel);
                visible_peak        = std::fmax(visible_peak,
                                                value_vec[n_column]);
            }

            content.channel_vec.push_back(value_vec);
        }
    }

    content.max_value  = (in_stat.max_value > 0.0f) ? in_stat.max_value
                                                    : Stats::Utils::get_nice_ceiling(visible_peak);
    content.span_label = Stats::Utils::get_span_label(m_graph_span);

    content.scale_label = Stats::Utils::format_value(content.max_value,
                                                     in_stat.unit);

    if (latest_ptr != nullptr)
    {
        const bool is_single = (latest_ptr->value_vec.size() == 1);

        for (size_t n_channel = 0; n_channel < latest_ptr->value_vec.size(); n_channel++)
        {
            const std::string value_text = Stats::Utils::format_value(latest_ptr->value_vec[n_channel],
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
    const Stats::HostRecordVec& host_vec   = m_registry.get_hosts();
    const Stats::HostRecord*    record_ptr = m_registry.find_host_ptr(m_host_id);

    UI::Widgets::TabContentVec tab_vec;

    for (const Stats::HostRecord& record : host_vec)
    {
        UI::Widgets::TabContent tab;

        tab.is_selected = (record.descriptor.id == m_host_id);
        tab.is_stale    = record.is_stale;
        tab.label       = record.descriptor.name;

        tab_vec.push_back(tab);
    }

    m_view.show_tabs(tab_vec);

    if (record_ptr == nullptr)
    {
        m_view.show_searching();
    }
    else
    {
        Stats::StringVec name_vec;
        uint32_t         selected_index = 0;

        for (const Stats::StatDescriptor& stat : record_ptr->descriptor.stat_vec)
        {
            if (stat.id == m_stat_id)
            {
                selected_index = static_cast<uint32_t>(name_vec.size() );
            }

            name_vec.push_back(stat.name);
        }

        m_view.show_stat_names    (name_vec);
        m_view.show_stat_selection(selected_index);
    }
}

void PCStats::Device::Stats::UIControllers::DashboardController::show_table(const Stats::StatDescriptor& in_stat)
{
    const Stats::StatSample* latest_ptr = m_registry.find_latest_ptr(m_host_id,
                                                                     m_stat_id);
    const size_t             n_columns  = in_stat.channel_name_vec.size();

    UI::Widgets::TableContent content;

    content.column_name_vec = in_stat.channel_name_vec;

    if (latest_ptr != nullptr)
    {
        for (size_t n_row = 0; n_row < latest_ptr->row_name_vec.size(); n_row++)
        {
            UI::Widgets::TableRow row;

            row.name = latest_ptr->row_name_vec[n_row];

            for (size_t n_column = 0; n_column < n_columns; n_column++)
            {
                const size_t n_value = n_row * n_columns + n_column;

                if (n_value < latest_ptr->value_vec.size() )
                {
                    const std::string cell = Stats::Utils::format_value(latest_ptr->value_vec[n_value],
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

    // A touch is answered at once; data waits for its frame.
    if (m_is_layout_stale ||
        is_frame_due)
    {
        uint32_t revision = 0;

        keep_selection_valid();

        revision = m_registry.get_revision();

        if (m_is_layout_stale             ||
            revision != m_shown_revision)
        {
            show_layout ();
            show_content();

            m_has_new_data    = false;
            m_is_layout_stale = false;
            m_shown_revision  = revision;
        }
        else
        if (m_has_new_data)
        {
            show_content();

            m_has_new_data = false;
        }

        {
            const uint32_t achieved_rate_hz = m_pacer.get_achieved_rate_hz();

            m_view.show_frame_rate(achieved_rate_hz);
        }
    }
}

#include "dashboard_view.h"

#include <cstdlib>
#include <memory>
#include <string>

#include "../../ui/core/greyscale_painter.h"
#include "../../ui/core/theme.h"
#include "../../ui/core/utils.h"

namespace PCStats::Device::Stats::UIViews
{
    static constexpr int32_t BODY_TOP_Y     = 34;
    static constexpr int32_t CONTENT_X      = 92;
    static constexpr int32_t CONTENT_TOP_Y  = 58;
    static constexpr int32_t FOOTER_HEIGHT  = 18;
    static constexpr int32_t ITEM_HEIGHT    = 34;
    static constexpr int32_t LIST_WIDTH     = 88;
    static constexpr int32_t RIGHT_MARGIN   = 4;
    static constexpr int32_t TAB_HEIGHT     = 28;
    static constexpr int32_t TAB_TOP_Y      = 2;
    static constexpr int32_t WIFI_WIDTH     = 52;
    static constexpr int32_t WIFI_X         = 266;
}

PCStats::Device::Stats::UIViews::DashboardView::DashboardView(IDashboardViewListener& in_listener)
    :m_bar_chart  (UI::Core::Utils::make_rect(CONTENT_X + RIGHT_MARGIN,
                                              CONTENT_TOP_Y,
                                              UI::Core::Theme::SCREEN_WIDTH - CONTENT_X - 2 * RIGHT_MARGIN,
                                              UI::Core::Theme::SCREEN_HEIGHT - CONTENT_TOP_Y - FOOTER_HEIGHT) ),
     m_listener   (in_listener),
     m_stat_list  (UI::Core::Utils::make_rect(0,
                                              BODY_TOP_Y,
                                              LIST_WIDTH,
                                              UI::Core::Theme::SCREEN_HEIGHT - BODY_TOP_Y) ),
     m_stat_table (make_table_rect() ),
     m_tab_strip  (make_tab_rect(),
                   [this](const uint32_t in_index) { m_listener.on_host_selected(in_index); }),
     m_time_graph (make_content_rect(),
                   [this] { m_listener.on_graph_tapped(); }),
     m_wifi_button(UI::Core::Utils::make_rect(WIFI_X,
                                              TAB_TOP_Y,
                                              WIFI_WIDTH,
                                              TAB_HEIGHT),
                   /* in_touch_padding */ 2,
                   "Wi-Fi",
                   {UI::Core::Theme::COLOR_SURFACE_RAISED,
                    /* has_preview */ false,
                    UI::Core::FontSize::SMALL,
                    UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
                    UI::Core::Theme::COLOR_TEXT},
                   [this] { m_listener.on_wifi_requested(); })
{
    add_widget(&m_tab_strip);
    add_widget(&m_wifi_button);
    add_widget(&m_stat_list);
    add_widget(&m_bar_chart);
    add_widget(&m_stat_table);
    add_widget(&m_time_graph);

    show_only(nullptr);
}

void PCStats::Device::Stats::UIViews::DashboardView::draw(UI::Core::IPainter& in_painter) const
{
    if (m_link_notice != LinkNotice::NONE)
    {
        UI::Core::GreyscalePainter greyscale_painter(in_painter,
                                                     BODY_TOP_Y);

        ScreenBase::draw        (greyscale_painter);
        draw_disconnected_notice(in_painter);
    }
    else
    {
        ScreenBase::draw(in_painter);
    }
}

void PCStats::Device::Stats::UIViews::DashboardView::draw_content(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t ENTRY_GAP       = 12;
    constexpr int32_t HEADER_CENTER_Y = 45;

    const UI::Core::Rect separator_rect = UI::Core::Utils::make_rect(LIST_WIDTH,
                                                                     BODY_TOP_Y,
                                                                     1,
                                                                     UI::Core::Theme::SCREEN_HEIGHT - BODY_TOP_Y);

    if (m_is_searching)
    {
        // A notice stands in its place.
        if (m_link_notice == LinkNotice::NONE)
        {
            const UI::Core::Point message_anchor = UI::Core::Utils::make_point(UI::Core::Theme::SCREEN_WIDTH  / 2,
                                                                               UI::Core::Theme::SCREEN_HEIGHT / 2);

            in_painter.draw_text("Searching for PCs\xE2\x80\xA6",
                                 message_anchor,
                                 UI::Core::FontSize::BODY,
                                 UI::Core::TextAlign::CENTER,
                                 UI::Core::Theme::COLOR_TEXT_DIM);
        }
    }
    else
    {
        const UI::Core::Rect  footer_rect = make_footer_rect();
        const UI::Core::Point rate_anchor = UI::Core::Utils::make_point(footer_rect.x + footer_rect.width,
                                                                        footer_rect.y + footer_rect.height / 2);
        const std::string     rate_text   = std::to_string(m_frame_rate_hz) +
                                            " fps";

        int32_t entry_x = CONTENT_X + RIGHT_MARGIN;

        in_painter.fill_rect(separator_rect,
                             UI::Core::Theme::COLOR_SURFACE_RAISED);
        in_painter.draw_text(rate_text.c_str(),
                             rate_anchor,
                             UI::Core::FontSize::SMALL,
                             UI::Core::TextAlign::RIGHT,
                             UI::Core::Theme::COLOR_TEXT_DIM);

        for (const HeaderEntry& entry : m_header_entry_vec)
        {
            const UI::Core::Point entry_anchor = UI::Core::Utils::make_point(entry_x,
                                                                             HEADER_CENTER_Y);

            in_painter.draw_text(entry.text.c_str(),
                                 entry_anchor,
                                 UI::Core::FontSize::SMALL,
                                 UI::Core::TextAlign::LEFT,
                                 entry.color);

            entry_x += in_painter.get_text_width(entry.text.c_str(),
                                                 UI::Core::FontSize::SMALL) + ENTRY_GAP;
        }
    }
}

void PCStats::Device::Stats::UIViews::DashboardView::draw_disconnected_notice(UI::Core::IPainter& in_painter) const
{
    constexpr int32_t HEIGHT = 40;
    constexpr int32_t WIDTH  = 200;

    // In the middle of the content, clear of the stat list; of the body while there is no list.
    const UI::Core::Rect  area_rect   = m_is_searching ? make_body_rect   ()
                                                       : make_content_rect();
    const UI::Core::Rect  notice_rect = UI::Core::Utils::make_rect(area_rect.x + (area_rect.width  - WIDTH)  / 2,
                                                                   area_rect.y + (area_rect.height - HEIGHT) / 2,
                                                                   WIDTH,
                                                                   HEIGHT);
    const UI::Core::Point center      = UI::Core::Utils::get_center(notice_rect);
    const char* const     text_ptr    = get_notice_text_ptr();

    in_painter.fill_round_rect(notice_rect,
                               UI::Core::Theme::CORNER_RADIUS,
                               UI::Core::Theme::COLOR_SURFACE);
    in_painter.draw_text      (text_ptr,
                               center,
                               UI::Core::FontSize::BODY,
                               UI::Core::TextAlign::CENTER,
                               UI::Core::Theme::COLOR_FAILURE);
}

const char* PCStats::Device::Stats::UIViews::DashboardView::get_notice_text_ptr() const
{
    const char* result_ptr = nullptr;

    switch (m_link_notice)
    {
        case LinkNotice::PC_DISCONNECTED:
        {
            result_ptr = "PC disconnected";

            break;
        }

        case LinkNotice::WIFI_DISCONNECTED:
        {
            result_ptr = "Wi-Fi disconnected";

            break;
        }

        case LinkNotice::NONE:
        default:
        {
            // There is no notice to draw then.
            ::abort();
        }
    }

    return result_ptr;
}

PCStats::Device::UI::Core::Rect PCStats::Device::Stats::UIViews::DashboardView::make_body_rect()
{
    return UI::Core::Utils::make_rect(0,
                                      BODY_TOP_Y,
                                      UI::Core::Theme::SCREEN_WIDTH,
                                      UI::Core::Theme::SCREEN_HEIGHT - BODY_TOP_Y);
}

PCStats::Device::UI::Core::Rect PCStats::Device::Stats::UIViews::DashboardView::make_content_rect()
{
    return UI::Core::Utils::make_rect(CONTENT_X,
                                      CONTENT_TOP_Y,
                                      UI::Core::Theme::SCREEN_WIDTH - CONTENT_X,
                                      UI::Core::Theme::SCREEN_HEIGHT - CONTENT_TOP_Y);
}

PCStats::Device::UI::Core::Rect PCStats::Device::Stats::UIViews::DashboardView::make_footer_rect()
{
    constexpr int32_t WIDTH = 48;

    return UI::Core::Utils::make_rect(UI::Core::Theme::SCREEN_WIDTH - RIGHT_MARGIN - WIDTH,
                                      UI::Core::Theme::SCREEN_HEIGHT - FOOTER_HEIGHT,
                                      WIDTH,
                                      FOOTER_HEIGHT);
}

PCStats::Device::UI::Core::Rect PCStats::Device::Stats::UIViews::DashboardView::make_tab_rect()
{
    constexpr int32_t GAP   = 4;
    constexpr int32_t TAB_X = 2;

    return UI::Core::Utils::make_rect(TAB_X,
                                      TAB_TOP_Y,
                                      WIFI_X - GAP - TAB_X,
                                      TAB_HEIGHT);
}

PCStats::Device::UI::Core::Rect PCStats::Device::Stats::UIViews::DashboardView::make_table_rect()
{
    // A table has no header line, so it starts where that would be.
    return UI::Core::Utils::make_rect(CONTENT_X,
                                      BODY_TOP_Y,
                                      UI::Core::Theme::SCREEN_WIDTH - CONTENT_X,
                                      UI::Core::Theme::SCREEN_HEIGHT - BODY_TOP_Y - FOOTER_HEIGHT);
}

void PCStats::Device::Stats::UIViews::DashboardView::show_bars(const UI::Widgets::BarChartContent& in_content)
{
    const UI::Core::Rect content_rect = make_content_rect();

    m_bar_chart.set_content(in_content);
    show_only              (&m_bar_chart);
    invalidate             (content_rect);
}

void PCStats::Device::Stats::UIViews::DashboardView::show_disconnected(const LinkNotice in_notice)
{
    if (in_notice != m_link_notice)
    {
        const UI::Core::Rect body_rect = make_body_rect();

        m_link_notice = in_notice;

        invalidate(body_rect);
    }
}

void PCStats::Device::Stats::UIViews::DashboardView::show_frame_rate(const uint32_t in_rate_hz)
{
    if (in_rate_hz != m_frame_rate_hz)
    {
        const UI::Core::Rect footer_rect = make_footer_rect();

        m_frame_rate_hz = in_rate_hz;

        invalidate(footer_rect);
    }
}

void PCStats::Device::Stats::UIViews::DashboardView::show_graph(const UI::Widgets::TimeGraphContent& in_content)
{
    const UI::Core::Rect content_rect = make_content_rect();

    m_time_graph.set_content(in_content);
    show_only               (&m_time_graph);
    invalidate              (content_rect);
}

void PCStats::Device::Stats::UIViews::DashboardView::show_header(const HeaderEntryVec& in_entry_vec)
{
    const UI::Core::Rect header_rect = UI::Core::Utils::make_rect(CONTENT_X,
                                                                  BODY_TOP_Y,
                                                                  UI::Core::Theme::SCREEN_WIDTH - CONTENT_X,
                                                                  CONTENT_TOP_Y - BODY_TOP_Y);

    m_header_entry_vec = in_entry_vec;

    invalidate(header_rect);
}

void PCStats::Device::Stats::UIViews::DashboardView::show_only(const UI::Widgets::WidgetBase* in_widget_ptr)
{
    m_bar_chart.set_visible (in_widget_ptr == &m_bar_chart);
    m_stat_table.set_visible(in_widget_ptr == &m_stat_table);
    m_time_graph.set_visible(in_widget_ptr == &m_time_graph);
}

void PCStats::Device::Stats::UIViews::DashboardView::show_searching()
{
    const UI::Core::Rect body_rect = make_body_rect();

    m_header_entry_vec.clear();
    m_item_ptr_vec.clear    ();
    m_stat_name_vec.clear   ();
    m_stat_list.clear_items ();
    show_only               (nullptr);

    m_is_searching = true;

    invalidate(body_rect);
}

void PCStats::Device::Stats::UIViews::DashboardView::show_stat_names(const Protocol::StringVec& in_name_vec)
{
    const bool is_changed = m_is_searching                  ||
                            in_name_vec != m_stat_name_vec;

    // Rebuilding would lose the scroll position.
    if (is_changed)
    {
        const UI::Core::Rect body_rect = make_body_rect();

        m_item_ptr_vec.clear   ();
        m_stat_list.clear_items();

        for (uint32_t n_stat = 0; n_stat < in_name_vec.size(); n_stat++)
        {
            const UI::Core::Rect          item_rect         = UI::Core::Utils::make_rect(0,
                                                                                         0,
                                                                                         LIST_WIDTH,
                                                                                         ITEM_HEIGHT);
            const UI::Widgets::ActionFunc on_activated_func = [this, n_stat]
            {
                m_listener.on_stat_selected(n_stat);
            };

            std::unique_ptr<UI::Widgets::StatListItem> item_ptr(new UI::Widgets::StatListItem(item_rect,
                                                                                              in_name_vec[n_stat],
                                                                                              on_activated_func) );

            m_item_ptr_vec.push_back(item_ptr.get() );
            m_stat_list.add_item    (std::move(item_ptr) );
        }

        m_is_searching  = false;
        m_stat_name_vec = in_name_vec;

        invalidate(body_rect);
    }
}

void PCStats::Device::Stats::UIViews::DashboardView::show_stat_selection(const uint32_t in_stat_index)
{
    const UI::Core::Rect list_rect = m_stat_list.get_bounds();

    for (uint32_t n_item = 0; n_item < m_item_ptr_vec.size(); n_item++)
    {
        m_item_ptr_vec[n_item]->set_selected(n_item == in_stat_index);
    }

    invalidate(list_rect);
}

void PCStats::Device::Stats::UIViews::DashboardView::show_table(const UI::Widgets::TableContent& in_content)
{
    const UI::Core::Rect table_rect = make_table_rect();

    m_stat_table.set_content(in_content);
    show_only               (&m_stat_table);
    invalidate              (table_rect);
}

void PCStats::Device::Stats::UIViews::DashboardView::show_tabs(const UI::Widgets::TabContentVec& in_tab_vec)
{
    const UI::Core::Rect tab_rect = make_tab_rect();

    m_tab_strip.set_tabs(in_tab_vec);
    invalidate          (tab_rect);
}

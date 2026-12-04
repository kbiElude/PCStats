#include "network_list_view.h"

#include <memory>

#include "../../ui/core/theme.h"
#include "../../ui/core/utils.h"
#include "../../ui/widgets/network_row.h"

namespace PCStats::Device::Wifi::UIViews
{
    static constexpr int32_t BACK_WIDTH     = 56;
    static constexpr int32_t BUTTON_GAP     = 8;
    static constexpr int32_t RESCAN_HEIGHT  = 32;
    static constexpr int32_t RESCAN_PADDING = 4;
    static constexpr int32_t RESCAN_WIDTH   = 80;
    // From the right edge of the screen to the left edge of the button.
    static constexpr int32_t RESCAN_INSET   = RESCAN_WIDTH + BUTTON_GAP;
}

PCStats::Device::Wifi::UIViews::NetworkListView::NetworkListView(INetworkListViewListener& in_listener)
    :m_back_button  (UI::Core::Utils::make_rect(UI::Core::Theme::SCREEN_WIDTH - RESCAN_INSET - BUTTON_GAP - BACK_WIDTH,
                                                (UI::Core::Theme::HEADER_HEIGHT - RESCAN_HEIGHT) / 2,
                                                BACK_WIDTH,
                                                RESCAN_HEIGHT),
                     RESCAN_PADDING,
                     "Back",
                     {UI::Core::Theme::COLOR_SURFACE_RAISED,
                      /* has_preview */ false,
                      UI::Core::FontSize::SMALL,
                      UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
                      UI::Core::Theme::COLOR_TEXT},
                     [this] { m_listener.on_back_requested(); }),
     m_list         (make_list_rect() ),
     m_listener     (in_listener),
     m_rescan_button(UI::Core::Utils::make_rect(UI::Core::Theme::SCREEN_WIDTH - RESCAN_INSET,
                                                (UI::Core::Theme::HEADER_HEIGHT - RESCAN_HEIGHT) / 2,
                                                RESCAN_WIDTH,
                                                RESCAN_HEIGHT),
                     RESCAN_PADDING,
                     "Rescan",
                     {UI::Core::Theme::COLOR_SURFACE_RAISED,
                      /* has_preview */ false,
                      UI::Core::FontSize::SMALL,
                      UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
                      UI::Core::Theme::COLOR_TEXT},
                     [this] { m_listener.on_rescan_requested(); })
{
    m_back_button.set_visible(/* in_is_visible */ false);

    add_widget(&m_list);
    add_widget(&m_back_button);
    add_widget(&m_rescan_button);
}

void PCStats::Device::Wifi::UIViews::NetworkListView::draw_content(UI::Core::IPainter& in_painter) const
{
    const UI::Core::Point title_anchor = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN,
                                                                     UI::Core::Theme::HEADER_HEIGHT / 2);

    // Short enough to leave room for both buttons.
    in_painter.draw_text("Networks",
                         title_anchor,
                         UI::Core::FontSize::TITLE,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT);

    if (m_message_ptr != nullptr)
    {
        const UI::Core::Point message_anchor = UI::Core::Utils::get_center(m_list.get_bounds() );

        in_painter.draw_text(m_message_ptr,
                             message_anchor,
                             UI::Core::FontSize::BODY,
                             UI::Core::TextAlign::CENTER,
                             UI::Core::Theme::COLOR_TEXT_DIM);
    }
}

uint32_t PCStats::Device::Wifi::UIViews::NetworkListView::get_n_signal_bars(const int32_t in_rssi_dbm)
{
    constexpr int32_t FOUR_BARS_DBM  = -55;
    constexpr int32_t THREE_BARS_DBM = -67;
    constexpr int32_t TWO_BARS_DBM   = -75;

    uint32_t result = 1;

    if (in_rssi_dbm >= FOUR_BARS_DBM)
    {
        result = 4;
    }
    else
    if (in_rssi_dbm >= THREE_BARS_DBM)
    {
        result = 3;
    }
    else
    if (in_rssi_dbm >= TWO_BARS_DBM)
    {
        result = 2;
    }

    return result;
}

PCStats::Device::UI::Core::Rect PCStats::Device::Wifi::UIViews::NetworkListView::make_list_rect()
{
    return UI::Core::Utils::make_rect(0,
                                      UI::Core::Theme::HEADER_HEIGHT,
                                      UI::Core::Theme::SCREEN_WIDTH,
                                      UI::Core::Theme::SCREEN_HEIGHT - UI::Core::Theme::HEADER_HEIGHT);
}

void PCStats::Device::Wifi::UIViews::NetworkListView::show_back_button(const bool in_is_shown)
{
    const UI::Core::Rect button_rect = m_back_button.get_bounds();

    m_back_button.set_visible(in_is_shown);

    invalidate(button_rect);
}

void PCStats::Device::Wifi::UIViews::NetworkListView::show_message(const char* in_message_ptr)
{
    m_message_ptr = in_message_ptr;

    invalidate(m_list.get_bounds() );
}

void PCStats::Device::Wifi::UIViews::NetworkListView::show_networks(const Wifi::WifiNetworkVec& in_network_vec)
{
    uint32_t network_index = 0;

    m_list.clear_items();

    for (const Wifi::WifiNetwork& network : in_network_vec)
    {
        UI::Widgets::NetworkRowContent content;

        const UI::Widgets::ActionFunc on_selected_func = [this, network_index]
        {
            m_listener.on_network_selected(network_index);
        };

        content.is_secured    = network.is_secured;
        content.n_signal_bars = get_n_signal_bars(network.rssi_dbm);
        content.name          = network.name;

        std::unique_ptr<UI::Widgets::WidgetBase> row_ptr(new UI::Widgets::NetworkRow(0,
                                                                                     content,
                                                                                     on_selected_func) );

        m_list.add_item(std::move(row_ptr) );

        network_index++;
    }

    show_message(in_network_vec.empty() ? "No networks found"
                                        : nullptr);
}

void PCStats::Device::Wifi::UIViews::NetworkListView::show_scan_failure()
{
    m_list.clear_items();

    show_message("Scan failed. Tap Rescan.");
}

void PCStats::Device::Wifi::UIViews::NetworkListView::show_scanning()
{
    m_list.clear_items();

    show_message("Scanning…");
}

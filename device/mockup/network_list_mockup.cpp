#include "network_list_mockup.h"

#include "../ui/core/theme.h"
#include "../ui/core/utils.h"

PCStats::Device::Mockup::NetworkListMockup::NetworkListMockup(const UI::Widgets::ActionFunc& in_on_network_selected_func)
{
    constexpr int32_t RESCAN_HEIGHT  = 32;
    constexpr int32_t RESCAN_PADDING = 6;
    constexpr int32_t RESCAN_WIDTH   = 80;

    static const UI::Widgets::NetworkRowContent SAMPLE_NETWORK_ARRAY[] =
    {
        {true,  4, "HomeNet"},
        {true,  3, "Office-2G"},
        {false, 2, "Zażółć Café"},
        {true,  1, "Neighbour"},
    };

    const UI::Core::Rect rescan_rect = UI::Core::Utils::make_rect(UI::Core::Theme::SCREEN_WIDTH - RESCAN_WIDTH - 8,
                                                                  (UI::Core::Theme::HEADER_HEIGHT - RESCAN_HEIGHT) / 2,
                                                                  RESCAN_WIDTH,
                                                                  RESCAN_HEIGHT);

    const UI::Widgets::ButtonStyle rescan_style =
    {
        UI::Core::Theme::COLOR_SURFACE_RAISED,
        /* has_preview */ false,
        UI::Core::FontSize::SMALL,
        UI::Core::Theme::COLOR_SURFACE_RAISED_PRESSED,
        UI::Core::Theme::COLOR_TEXT
    };

    // Rescanning has nothing to do in a mockup.
    const UI::Widgets::ActionFunc on_rescan_func = [] {};

    int32_t top_y = UI::Core::Theme::HEADER_HEIGHT;

    m_rescan_button_ptr.reset(new UI::Widgets::Button(rescan_rect,
                                                      RESCAN_PADDING,
                                                      "Rescan",
                                                      rescan_style,
                                                      on_rescan_func) );

    add_widget(m_rescan_button_ptr.get() );

    for (const UI::Widgets::NetworkRowContent& content : SAMPLE_NETWORK_ARRAY)
    {
        m_row_ptr_vec.emplace_back(new UI::Widgets::NetworkRow(top_y,
                                                               content,
                                                               in_on_network_selected_func) );

        add_widget(m_row_ptr_vec.back().get() );

        top_y += UI::Core::Theme::LIST_ROW_HEIGHT;
    }
}

void PCStats::Device::Mockup::NetworkListMockup::draw_content(UI::Core::IPainter& in_painter) const
{
    const UI::Core::Point title_anchor = UI::Core::Utils::make_point(UI::Core::Theme::MARGIN,
                                                                     UI::Core::Theme::HEADER_HEIGHT / 2);

    in_painter.draw_text("Wi-Fi networks",
                         title_anchor,
                         UI::Core::FontSize::TITLE,
                         UI::Core::TextAlign::LEFT,
                         UI::Core::Theme::COLOR_TEXT);
}

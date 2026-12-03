#pragma once

#include <memory>
#include <vector>

#include "../ui/screens/screen_base.h"
#include "../ui/widgets/button.h"
#include "../ui/widgets/network_row.h"

namespace PCStats::Device::Mockup
{
    class NetworkListMockup : public UI::Screens::ScreenBase
    {
    public:
        explicit NetworkListMockup(const UI::Widgets::ActionFunc& in_on_network_selected_func);

    protected:
        void draw_content(UI::Core::IPainter& in_painter) const override;

    private:
        std::unique_ptr<UI::Widgets::Button>                  m_rescan_button_ptr;
        std::vector<std::unique_ptr<UI::Widgets::NetworkRow>> m_row_ptr_vec;
    };
}

#pragma once

#include "../../app/i_window_controller.h"
#include "../../ui/widgets/types.h"
#include "../network_state_manager.h"
#include "../ui_views/connection_result_view.h"
#include "../ui_views/i_connection_result_view_listener.h"
#include "types.h"

namespace PCStats::Device::Wifi::UIControllers
{
    // Drives the connection result window: shows how the last connection ended and decides what can be done then.
    class ConnectionResultController : public App::IWindowController,
                                       public UIViews::IConnectionResultViewListener
    {
    public:
        ConnectionResultController(const Wifi::NetworkStateManager& in_network_state_manager,
                                   const UI::Widgets::ActionFunc&   in_on_change_network_func,
                                   const UI::Widgets::ActionFunc&   in_on_done_func,
                                   const CredentialsFunc&           in_on_edit_password_func,
                                   const CredentialsFunc&           in_on_retry_func);

        UI::Screens::IScreen& get_screen                 ()                         override;
        void                  on_change_network_requested()                         override;
        void                  on_done_requested          ()                         override;
        void                  on_enter                   ()                         override;
        void                  on_remedy_requested        ()                         override;
        void                  tick                       (const uint32_t in_now_ms) override;

    private:
        bool offers_password_edit() const;

        const Wifi::NetworkStateManager& m_network_state_manager;
        const UI::Widgets::ActionFunc    m_on_change_network_func;
        const UI::Widgets::ActionFunc    m_on_done_func;
        const CredentialsFunc            m_on_edit_password_func;
        const CredentialsFunc            m_on_retry_func;
        UIViews::ConnectionResultView    m_view;
    };
}

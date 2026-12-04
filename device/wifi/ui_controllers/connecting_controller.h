#pragma once

#include "../../app/i_window_controller.h"
#include "../../ui/widgets/types.h"
#include "../i_wifi_credential_store.h"
#include "../network_state_manager.h"
#include "../persistent_connector.h"
#include "../ui_views/connecting_view.h"
#include "../ui_views/i_connecting_view_listener.h"

namespace PCStats::Device::Wifi::UIControllers
{
    // Drives the connecting window: runs one connection, remembers a network that worked and records how it ended.
    class ConnectingController : public App::IWindowController,
                                 public UIViews::IConnectingViewListener
    {
    public:
        ConnectingController(Wifi::IWifiRadio&              in_radio,
                             Wifi::NetworkStateManager&     in_network_state_manager,
                             Wifi::IWifiCredentialStore&    in_store,
                             const UI::Widgets::ActionFunc& in_on_cancel_func,
                             const UI::Widgets::ActionFunc& in_on_ended_func);

        UI::Screens::IScreen& get_screen         () override;
        void                  on_cancel_requested() override;
        // Starts connecting.
        void on_enter() override;
        // Names the network of the next opening.
        void open(const Wifi::WifiCredentials& in_credentials);
        // The same for the network remembered from before: it worked once, so any failure is tried again until it
        // connects or is cancelled, even one that looks like a wrong password (a weak signal can look the same).
        void open_remembered(const Wifi::WifiCredentials& in_credentials);
        void tick           (const uint32_t               in_now_ms)      override;

    private:
        void report_outcome();
        void show_progress ();

        Wifi::PersistentConnector     m_connector;
        Wifi::WifiCredentials         m_credentials;
        uint32_t                      m_n_extra_rounds = 0;
        Wifi::NetworkStateManager&    m_network_state_manager;
        const UI::Widgets::ActionFunc m_on_cancel_func;
        const UI::Widgets::ActionFunc m_on_ended_func;
        Wifi::IWifiCredentialStore&   m_store;
        UIViews::ConnectingView       m_view;
    };
}

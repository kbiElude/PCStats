#pragma once

#include "../../app/i_window_controller.h"
#include "../../ui/widgets/types.h"
#include "../i_wifi_credential_store.h"
#include "../ui_views/connecting_view.h"
#include "../ui_views/i_connecting_view_listener.h"
#include "../wifi_connector.h"
#include "types.h"

namespace PCStats::Device::Wifi::UIControllers
{
    // Drives the connecting window: runs one connection, remembers a network that worked and passes on how it ended.
    class ConnectingController : public App::IWindowController,
                                 public UIViews::IConnectingViewListener
    {
    public:
        ConnectingController(Wifi::IWifiRadio&              in_radio,
                             Wifi::IWifiCredentialStore&    in_store,
                             const UI::Widgets::ActionFunc& in_on_cancel_func,
                             const ConnectionEndedFunc&     in_on_ended_func);

        UI::Screens::IScreen& get_screen         () override;
        void                  on_cancel_requested() override;
        // Starts connecting.
        void on_enter() override;
        // Names the network of the next opening.
        void open(const Wifi::WifiCredentials& in_credentials);
        void tick(const uint32_t               in_now_ms) override;

    private:
        void report_outcome();
        void show_progress ();

        Wifi::WifiConnector           m_connector;
        Wifi::WifiCredentials         m_credentials;
        const UI::Widgets::ActionFunc m_on_cancel_func;
        const ConnectionEndedFunc     m_on_ended_func;
        Wifi::IWifiCredentialStore&   m_store;
        UIViews::ConnectingView       m_view;
    };
}

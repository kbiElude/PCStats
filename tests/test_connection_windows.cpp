#include <gtest/gtest.h>

#include <string>

#include "fake_wifi_credential_store.h"
#include "fake_wifi_radio.h"
#include "text_recording_painter.h"
#include "wifi/ui_controllers/connecting_controller.h"
#include "wifi/ui_controllers/connection_result_controller.h"

namespace Wifi = PCStats::Device::Wifi;

namespace
{
    struct ConnectingFixture
    {
        ConnectingFixture()
            :controller(radio,
                        network_state_manager,
                        store,
                        [this] { n_cancels++; },
                        [this] { n_ends++; })
        {
            controller.open    ({"Home", "password"});
            controller.on_enter();
        }

        FakeWifiRadio                             radio;
        FakeWifiCredentialStore                   store;
        int                                       n_cancels  = 0;
        int                                       n_ends     = 0;
        Wifi::NetworkStateManager                 network_state_manager;
        Wifi::UIControllers::ConnectingController controller;
    };

    struct ResultFixture
    {
        ResultFixture()
            :controller(network_state_manager,
                        [this] { n_changes++; },
                        [this] { n_dones++; },
                        [this](const Wifi::WifiCredentials&) { n_edits++; },
                        [this](const Wifi::WifiCredentials&) { n_retries++; })
        {
        }

        void open(const Wifi::WifiFailureReason in_reason,
                  const char*                   in_password_ptr)
        {
            Wifi::WifiConnectionOutcome outcome;

            outcome.credentials         = {"Home", in_password_ptr};
            outcome.info.failure_reason = in_reason;

            network_state_manager.set_outcome(outcome);
            controller.on_enter              ();
        }

        bool shows(const std::string& in_text)
        {
            TextRecordingPainter painter;

            controller.get_screen().draw(painter);

            return painter.has_text(in_text);
        }

        int                                             n_changes = 0;
        int                                             n_dones   = 0;
        int                                             n_edits   = 0;
        int                                             n_retries = 0;
        Wifi::NetworkStateManager                       network_state_manager;
        Wifi::UIControllers::ConnectionResultController controller;
    };
}

TEST(ConnectingController, RemembersANetworkThatWorked)
{
    ConnectingFixture fixture;

    fixture.controller.tick(0);

    fixture.radio.connection_state = Wifi::WifiConnectionState::CONNECTED;

    fixture.controller.tick(100);
    fixture.controller.tick(200);

    EXPECT_EQ  (fixture.n_ends,         1);
    EXPECT_TRUE(fixture.network_state_manager.is_connected() );
    EXPECT_EQ  (fixture.store.n_saves,  1);
    EXPECT_EQ  (fixture.store.saved.name, "Home");
}

TEST(ConnectingController, RemembersNothingAfterAFailure)
{
    ConnectingFixture fixture;

    fixture.controller.tick(0);
    fixture.controller.tick(15000);

    EXPECT_EQ   (fixture.n_ends,        1);
    EXPECT_FALSE(fixture.network_state_manager.is_connected() );
    EXPECT_EQ   (fixture.store.n_saves, 0);
}

TEST(ConnectingController, CancelAbandonsTheAttempt)
{
    ConnectingFixture fixture;

    fixture.controller.tick               (0);
    fixture.controller.on_cancel_requested();
    fixture.controller.tick               (15000);

    EXPECT_EQ(fixture.n_cancels,           1);
    EXPECT_EQ(fixture.n_ends,              0);
    EXPECT_EQ(fixture.radio.n_disconnects, 1);
}

TEST(ConnectionResultController, OffersToEditAWrongPassword)
{
    ResultFixture fixture;

    fixture.open                          (Wifi::WifiFailureReason::AUTHENTICATION, "password");
    EXPECT_TRUE                           (fixture.shows("Edit password") );
    fixture.controller.on_remedy_requested();

    EXPECT_EQ(fixture.n_edits,   1);
    EXPECT_EQ(fixture.n_retries, 0);
}

TEST(ConnectionResultController, OffersToRetryOtherwise)
{
    ResultFixture fixture;

    fixture.open                          (Wifi::WifiFailureReason::NETWORK_NOT_FOUND, "password");
    EXPECT_TRUE                           (fixture.shows("Retry") );
    fixture.controller.on_remedy_requested();
    fixture.open                          (Wifi::WifiFailureReason::AUTHENTICATION, "");

    EXPECT_TRUE(fixture.shows("Retry") );
    EXPECT_EQ  (fixture.n_retries, 1);
}

TEST(ConnectionResultController, OffersToGoBackAfterASuccess)
{
    ResultFixture               fixture;
    Wifi::WifiConnectionOutcome outcome;

    outcome.credentials  = {"Home", "password"};
    outcome.is_connected = true;

    fixture.network_state_manager.set_outcome(outcome);
    fixture.controller.on_enter         ();
    EXPECT_TRUE                         (fixture.shows("Done") );
    fixture.controller.on_done_requested();

    EXPECT_EQ(fixture.n_dones, 1);
}

TEST(ConnectingController, TriesTheRememberedNetworkUntilCancelled)
{
    ConnectingFixture fixture;

    fixture.controller.open_remembered({"Home", "password"});
    fixture.controller.on_enter       ();

    // Nothing ever answers: round after round times out.
    for (uint32_t now_ms = 0; now_ms < 200000; now_ms += 100)
    {
        fixture.controller.tick(now_ms);
    }

    EXPECT_EQ(fixture.n_ends, 0);
    EXPECT_GT(fixture.radio.n_connects, 9);
}

TEST(ConnectingController, TriesTheRememberedNetworkAgainAfterARejection)
{
    ConnectingFixture fixture;

    fixture.controller.open_remembered({"Home", "password"});
    fixture.controller.on_enter       ();

    // Every attempt is rejected: the first round alone is over within 2 s.
    for (uint32_t now_ms = 0; now_ms < 20000; now_ms += 100)
    {
        if (now_ms % 600 == 100)
        {
            fixture.radio.connection_info.failure_reason = Wifi::WifiFailureReason::AUTHENTICATION;
            fixture.radio.connection_state               = Wifi::WifiConnectionState::FAILED;
        }

        fixture.controller.tick(now_ms);
    }

    EXPECT_EQ(fixture.n_ends, 0);
    EXPECT_GT(fixture.radio.n_connects, 9);
}

TEST(ConnectionResultController, FollowsAnEstablishedLink)
{
    ResultFixture               fixture;
    Wifi::WifiConnectionOutcome outcome;

    outcome.credentials     = {"Home", "password"};
    outcome.info.ip_address = "10.0.0.2";
    outcome.info.rssi_dbm   = -60;
    outcome.is_connected    = true;

    fixture.network_state_manager.set_outcome(outcome);
    fixture.controller.on_enter              ();
    EXPECT_TRUE                              (fixture.shows("-60 dBm") );

    fixture.network_state_manager.set_link(false, {});
    fixture.controller.tick               (0);
    EXPECT_TRUE                           (fixture.shows("Link lost") );
    EXPECT_TRUE                           (fixture.shows("Done") );

    fixture.network_state_manager.set_link(true, {Wifi::WifiFailureReason::OTHER, "10.0.0.3", -50});
    fixture.controller.tick               (0);
    EXPECT_TRUE                           (fixture.shows("10.0.0.3") );
    EXPECT_TRUE                           (fixture.shows("-50 dBm") );
}

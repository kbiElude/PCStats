#include <gtest/gtest.h>

#include "fake_wifi_radio.h"
#include "wifi/network_state_manager.h"
#include "wifi/persistent_connector.h"

namespace Wifi = PCStats::Device::Wifi;

TEST(PersistentConnector, StaysConnectingThroughItsRounds)
{
    FakeWifiRadio             radio;
    Wifi::PersistentConnector connector(radio);
    uint32_t                  n_changes = 0;
    uint32_t                  now_ms    = 0;

    connector.start({"Home", "password"}, 1);

    // Nothing ever answers: one round of 15 s, a pause, another round.
    for (; now_ms < 25000; now_ms += 100)
    {
        n_changes += connector.tick(now_ms) ? 1 : 0;
    }

    EXPECT_EQ(connector.get_state(), Wifi::WifiConnectionState::CONNECTING);

    for (; now_ms < 40000; now_ms += 100)
    {
        n_changes += connector.tick(now_ms) ? 1 : 0;
    }

    EXPECT_EQ(connector.get_state(), Wifi::WifiConnectionState::FAILED);
    EXPECT_EQ(n_changes,             1u);
}

TEST(PersistentConnector, CanBeCancelledDuringAPause)
{
    FakeWifiRadio             radio;
    Wifi::PersistentConnector connector(radio);

    connector.start({"Home", "password"}, 2);
    connector.tick (0);
    connector.tick (15000);
    connector.cancel();

    const int n_connects = radio.n_connects;

    connector.tick(30000);
    connector.tick(60000);

    EXPECT_EQ(connector.get_state(), Wifi::WifiConnectionState::IDLE);
    EXPECT_EQ(radio.n_connects,      n_connects);
}

TEST(NetworkStateManager, KeepsTheLastOutcomeWhileConnectingAgain)
{
    Wifi::NetworkStateManager   manager;
    Wifi::WifiConnectionOutcome outcome;

    outcome.credentials  = {"Home", "password"};
    outcome.is_connected = true;

    manager.set_outcome(outcome);
    EXPECT_TRUE        (manager.is_connected() );

    manager.set_connecting();

    EXPECT_FALSE(manager.is_connected() );
    EXPECT_EQ   (manager.get_last_outcome().credentials.name, "Home");
}

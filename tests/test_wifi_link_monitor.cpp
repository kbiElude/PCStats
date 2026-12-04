#include <gtest/gtest.h>

#include "fake_wifi_radio.h"
#include "wifi/wifi_link_monitor.h"

namespace Wifi = PCStats::Device::Wifi;

namespace
{
    // A link just established and watched; time moves in steps of 100 ms.
    struct MonitorFixture
    {
        MonitorFixture()
            :monitor(radio,
                     network_state_manager)
        {
            Wifi::WifiConnectionOutcome outcome;

            outcome.credentials  = {"Home", "password"};
            outcome.is_connected = true;

            network_state_manager.set_outcome(outcome);

            radio.is_link_up = true;

            monitor.start(outcome.credentials);
            run          (1000);
        }

        // Returns how often a change was reported.
        int run(const uint32_t in_duration_ms)
        {
            const uint32_t end_ms    = now_ms + in_duration_ms;
            int            n_changes = 0;

            for (; now_ms < end_ms; now_ms += 100)
            {
                n_changes += monitor.tick(now_ms) ? 1 : 0;
            }

            return n_changes;
        }

        FakeWifiRadio             radio;
        Wifi::NetworkStateManager network_state_manager;
        Wifi::WifiLinkMonitor     monitor;
        uint32_t                  now_ms = 0;
    };

    constexpr uint32_t RECOVERY_MS = Wifi::WifiLinkMonitor::RECOVERY_TIME_MS;
}

TEST(WifiLinkMonitor, ReportsALossOnceAndARecoveryByTheRadio)
{
    MonitorFixture fixture;

    fixture.radio.is_link_up = false;

    EXPECT_EQ   (fixture.run(RECOVERY_MS - 1000), 1);
    EXPECT_FALSE(fixture.network_state_manager.is_connected() );
    EXPECT_TRUE (fixture.network_state_manager.has_network () );

    fixture.radio.is_link_up           = true;
    fixture.radio.connection_info.rssi_dbm = -50;

    EXPECT_EQ  (fixture.run(1000),         1);
    EXPECT_TRUE(fixture.network_state_manager.is_connected() );
    EXPECT_EQ  (fixture.network_state_manager.get_link_info().rssi_dbm, -50);
    // The radio managed by itself.
    EXPECT_EQ  (fixture.radio.n_connects,  0);
}

TEST(WifiLinkMonitor, TriesItselfWhenTheRadioDoesNotRestoreTheLink)
{
    MonitorFixture fixture;

    fixture.radio.is_link_up = false;
    fixture.run(RECOVERY_MS - 1000);

    EXPECT_EQ(fixture.radio.n_connects, 0);

    fixture.run(2000);

    EXPECT_EQ(fixture.radio.n_connects,            1);
    EXPECT_EQ(fixture.radio.last_credentials.name, "Home");

    // An attempt that never gets an answer ends, and after a pause the next one starts.
    fixture.run(Wifi::WifiConnector::TIME_LIMIT_MS + RECOVERY_MS + 1000);

    EXPECT_EQ(fixture.radio.n_connects, 2);

    fixture.radio.connection_state = Wifi::WifiConnectionState::CONNECTED;
    fixture.radio.is_link_up       = true;

    EXPECT_EQ  (fixture.run(1000), 1);
    EXPECT_TRUE(fixture.network_state_manager.is_connected() );
}

TEST(WifiLinkMonitor, LeavesTheRadioAloneWhileToldTo)
{
    MonitorFixture fixture;

    fixture.monitor.set_recovery_allowed(false);

    fixture.radio.is_link_up = false;
    fixture.run(3 * RECOVERY_MS);

    EXPECT_EQ(fixture.radio.n_connects,    0);
    // Its own retrying is ended too.
    EXPECT_EQ(fixture.radio.n_disconnects, 1);

    fixture.monitor.set_recovery_allowed(true);
    fixture.run                         (500);

    EXPECT_EQ(fixture.radio.n_connects, 1);
}

TEST(WifiLinkMonitor, AbandonsAnAttemptWhenTheRadioIsNeeded)
{
    MonitorFixture fixture;

    fixture.radio.is_link_up = false;
    fixture.run(RECOVERY_MS + 1000);

    const int n_disconnects = fixture.radio.n_disconnects;

    fixture.monitor.set_recovery_allowed(false);
    fixture.run                         (3 * RECOVERY_MS);

    EXPECT_GT(fixture.radio.n_disconnects, n_disconnects);
    EXPECT_EQ(fixture.radio.n_connects,    1);
}

TEST(WifiLinkMonitor, DoesNothingAfterBeingStopped)
{
    MonitorFixture fixture;

    fixture.monitor.stop();

    fixture.radio.is_link_up = false;

    EXPECT_EQ(fixture.run(3 * RECOVERY_MS), 0);
    EXPECT_EQ(fixture.radio.n_connects,     0);
}

#include <gtest/gtest.h>

#include "fake_wifi_radio.h"
#include "wifi/wifi_connector.h"

namespace Wifi = PCStats::Device::Wifi;

namespace
{
    struct ConnectorFixture
    {
        ConnectorFixture()
            :connector(radio)
        {
            connector.start({"Home", "password"});
        }

        void fail(const Wifi::WifiFailureReason in_reason)
        {
            radio.connection_info.failure_reason = in_reason;
            radio.connection_state               = Wifi::WifiConnectionState::FAILED;
        }

        FakeWifiRadio       radio;
        Wifi::WifiConnector connector;
    };
}

TEST(WifiConnector, ConnectsOnTheFirstTickAndReportsSuccessOnce)
{
    ConnectorFixture fixture;

    EXPECT_EQ(fixture.radio.n_connects, 0);

    fixture.connector.tick(100);

    EXPECT_EQ(fixture.radio.n_connects, 1);

    fixture.radio.connection_info.ip_address = "10.0.0.7";
    fixture.radio.connection_state           = Wifi::WifiConnectionState::CONNECTED;

    EXPECT_TRUE (fixture.connector.tick(200) );
    EXPECT_FALSE(fixture.connector.tick(300) );
    EXPECT_EQ   (fixture.connector.get_info().ip_address, "10.0.0.7");
}

TEST(WifiConnector, GivesUpAfterThreeFailedAttempts)
{
    ConnectorFixture fixture;

    fixture.connector.tick(0);

    for (uint32_t now_ms = 100; now_ms <= 3000; now_ms += 100)
    {
        if (fixture.radio.connection_state == Wifi::WifiConnectionState::CONNECTING &&
            now_ms % 600                   == 0)
        {
            fixture.fail(Wifi::WifiFailureReason::AUTHENTICATION);
        }

        fixture.connector.tick(now_ms);
    }

    EXPECT_EQ(fixture.radio.n_connects,                 3);
    EXPECT_EQ(fixture.connector.get_state(),            Wifi::WifiConnectionState::FAILED);
    EXPECT_EQ(fixture.connector.get_info().failure_reason, Wifi::WifiFailureReason::AUTHENTICATION);
}

TEST(WifiConnector, TimesOutWhenNothingAnswers)
{
    ConnectorFixture fixture;

    fixture.connector.tick(1000);
    fixture.connector.tick(15999);

    EXPECT_EQ(fixture.connector.get_state(), Wifi::WifiConnectionState::CONNECTING);

    fixture.connector.tick(16000);

    EXPECT_EQ(fixture.connector.get_state(),               Wifi::WifiConnectionState::FAILED);
    EXPECT_EQ(fixture.connector.get_info().failure_reason, Wifi::WifiFailureReason::TIMEOUT);
}

TEST(WifiConnector, AnUninformativeReasonDoesNotReplaceAnInformativeOne)
{
    ConnectorFixture fixture;

    fixture.connector.tick(0);
    fixture.fail          (Wifi::WifiFailureReason::AUTHENTICATION);
    fixture.connector.tick(100);
    fixture.connector.tick(700);
    fixture.fail          (Wifi::WifiFailureReason::OTHER);
    fixture.connector.tick(800);
    fixture.connector.tick(15000);

    EXPECT_EQ(fixture.connector.get_info().failure_reason, Wifi::WifiFailureReason::AUTHENTICATION);
}

TEST(WifiConnector, CancelDisconnects)
{
    ConnectorFixture fixture;

    fixture.connector.tick  (0);
    fixture.connector.cancel();

    EXPECT_EQ   (fixture.radio.n_disconnects,   1);
    EXPECT_EQ   (fixture.connector.get_state(), Wifi::WifiConnectionState::IDLE);
    EXPECT_FALSE(fixture.connector.tick(100) );
}

TEST(WifiConnector, DisconnectsAsSoonAsAnAttemptFails)
{
    ConnectorFixture fixture;

    fixture.connector.tick(0);
    fixture.fail          (Wifi::WifiFailureReason::OTHER);
    fixture.connector.tick(100);

    EXPECT_EQ(fixture.radio.n_disconnects, 1);
    EXPECT_EQ(fixture.radio.n_connects,    1);
}

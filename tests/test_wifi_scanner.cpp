#include <gtest/gtest.h>

#include "fake_wifi_radio.h"
#include "wifi/wifi_scanner.h"

namespace Wifi = PCStats::Device::Wifi;

TEST(WifiScanner, ListsEachNameOnceStrongestFirstWithoutHiddenOnes)
{
    FakeWifiRadio    radio;
    Wifi::WifiScanner scanner(radio);

    radio.hear("Far",  -85);
    radio.hear("Home", -70);
    radio.hear("",     -30);
    radio.hear("Home", -45);
    radio.state = Wifi::WifiScanState::SUCCEEDED;

    scanner.start();

    ASSERT_TRUE(scanner.tick() );
    ASSERT_EQ  (scanner.get_networks().size(),       2u);
    EXPECT_EQ  (scanner.get_networks()[0].name,      "Home");
    EXPECT_EQ  (scanner.get_networks()[0].rssi_dbm,  -45);
    EXPECT_EQ  (scanner.get_networks()[1].name,      "Far");
}

TEST(WifiScanner, ReportsAScanThatCannotStart)
{
    FakeWifiRadio    radio;
    Wifi::WifiScanner scanner(radio);

    radio.can_start = false;

    scanner.start();

    EXPECT_EQ(scanner.get_state(), Wifi::WifiScanState::FAILED);
}

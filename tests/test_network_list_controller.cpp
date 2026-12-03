#include <gtest/gtest.h>

#include <string>

#include "fake_wifi_radio.h"
#include "ui/core/utils.h"
#include "wifi_setup/network_list_controller.h"

namespace Core      = PCStats::Device::UI::Core;
namespace Net       = PCStats::Device::Net;
namespace WifiSetup = PCStats::Device::WifiSetup;

namespace
{
    // Drives the controller the way the application does: through its screen.
    struct ControllerFixture
    {
        ControllerFixture()
            :controller(radio,
                        [this](const Net::WifiNetwork& in_network) { chosen_name = in_network.name; })
        {
        }

        void tap(const int32_t in_x,
                 const int32_t in_y)
        {
            Core::DirtyRegionList dirty;
            Core::TouchEvent      event;

            event.position = Core::Utils::make_point(in_x, in_y);
            event.phase    = Core::TouchPhase::PRESS;

            controller.get_screen().on_touch(event, &dirty);

            event.phase = Core::TouchPhase::RELEASE;

            controller.get_screen().on_touch(event, &dirty);
        }

        bool has_changes()
        {
            Core::DirtyRegionList dirty;

            controller.get_screen().collect_changes(&dirty);

            return (dirty.is_empty() == false);
        }

        FakeWifiRadio                    radio;
        std::string                      chosen_name;
        WifiSetup::NetworkListController controller;
    };
}

TEST(NetworkListController, ScansWhenOpenedAndRedrawsWhenTheScanEnds)
{
    ControllerFixture fixture;

    fixture.controller.on_enter();

    EXPECT_EQ  (fixture.radio.n_scans_started, 1);
    EXPECT_TRUE(fixture.has_changes() );

    fixture.controller.tick(0);

    EXPECT_FALSE(fixture.has_changes() );

    fixture.radio.state = Net::WifiScanState::SUCCEEDED;

    fixture.controller.tick(0);

    EXPECT_TRUE(fixture.has_changes() );
}

TEST(NetworkListController, TappedRowChoosesTheNetworkShownThere)
{
    ControllerFixture fixture;

    fixture.radio.hear("Weak",   -80);
    fixture.radio.hear("Strong", -40);
    fixture.radio.state = Net::WifiScanState::SUCCEEDED;

    fixture.controller.on_enter();
    fixture.controller.tick    (0);

    fixture.tap(100, 65);

    EXPECT_EQ(fixture.chosen_name, "Strong");

    fixture.tap(100, 115);

    EXPECT_EQ(fixture.chosen_name, "Weak");
}

TEST(NetworkListController, ReopeningKeepsTheListAndItsScrollPosition)
{
    ControllerFixture     fixture;
    Core::DirtyRegionList dirty;
    Core::TouchEvent      event;

    for (int n_network = 0; n_network < 8; n_network++)
    {
        const std::string name = "Net" + std::to_string(n_network);

        fixture.radio.hear(name.c_str(), -40 - n_network);
    }

    fixture.radio.state = Net::WifiScanState::SUCCEEDED;

    fixture.controller.on_enter();
    fixture.controller.tick    (0);

    // Scroll by two rows of 50, plus the drag threshold.
    event.phase    = Core::TouchPhase::PRESS;
    event.position = Core::Utils::make_point(100, 200);

    fixture.controller.get_screen().on_touch(event, &dirty);

    event.phase      = Core::TouchPhase::MOVE;
    event.position.y = 92;

    fixture.controller.get_screen().on_touch(event, &dirty);

    event.phase = Core::TouchPhase::RELEASE;

    fixture.controller.get_screen().on_touch(event, &dirty);

    fixture.controller.on_enter();
    fixture.tap                (100, 65);

    EXPECT_EQ(fixture.radio.n_scans_started, 1);
    EXPECT_EQ(fixture.chosen_name,           "Net2");
}

TEST(NetworkListController, ReopeningScansWhenThereIsNothingToShow)
{
    ControllerFixture fixture;

    fixture.radio.state = Net::WifiScanState::SUCCEEDED;

    fixture.controller.on_enter();
    fixture.controller.tick    (0);
    fixture.controller.on_enter();

    EXPECT_EQ(fixture.radio.n_scans_started, 2);

    fixture.radio.state = Net::WifiScanState::FAILED;

    fixture.controller.tick    (0);
    fixture.controller.on_enter();

    EXPECT_EQ(fixture.radio.n_scans_started, 3);
}

TEST(NetworkListController, RescanButtonScansAgainOnlyWhenIdle)
{
    ControllerFixture fixture;

    fixture.controller.on_enter();
    fixture.tap                (270, 20);

    EXPECT_EQ(fixture.radio.n_scans_started, 1);

    fixture.radio.state = Net::WifiScanState::FAILED;

    fixture.controller.tick(0);
    fixture.tap            (270, 20);

    EXPECT_EQ(fixture.radio.n_scans_started, 2);
}

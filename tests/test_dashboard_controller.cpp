#include <gtest/gtest.h>

#include <string>

#include "mock_host_data_generator.h"
#include "stats/ui_controllers/dashboard_controller.h"
#include "text_recording_painter.h"

namespace Stats = PCStats::Device::Stats;
namespace Tests = PCStats::Tests;

namespace
{
    struct DashboardFixture
    {
        DashboardFixture()
            :manager   ([this] { return now_ms; },
                        Stats::UIViews::DashboardView::N_GRAPH_COLUMNS),
             desktop   (manager, Tests::MockHost::DESKTOP),
             laptop    (manager, Tests::MockHost::LAPTOP),
             server    (manager, Tests::MockHost::SERVER),
             controller(manager,
                        network_state_manager,
                        screen_state_manager,
                        settings,
                        [this] { n_wifi_requests++; })
        {
            set_link           (true);
            controller.on_enter();
        }

        void set_link(const bool in_is_up)
        {
            network_state_manager.set_link(in_is_up, {});
        }

        // The made-up PCs are ticked here rather than by threads, so that runs repeat exactly.
        void run(const uint32_t in_duration_ms)
        {
            for (const uint32_t end_ms = now_ms + in_duration_ms; now_ms < end_ms; now_ms += 10)
            {
                desktop.tick   (now_ms);
                laptop.tick    (now_ms);
                server.tick    (now_ms);
                manager.refresh();
                controller.tick(now_ms);
            }
        }

        bool shows(const std::string& in_text)
        {
            TextRecordingPainter painter;

            controller.get_screen().draw(painter);

            return painter.has_text(in_text);
        }

        uint32_t                                  now_ms          = 0;
        int                                       n_wifi_requests = 0;
        Stats::HostDataManager                    manager;
        Tests::MockHostDataGenerator              desktop;
        Tests::MockHostDataGenerator              laptop;
        Tests::MockHostDataGenerator              server;
        PCStats::Device::Wifi::NetworkStateManager network_state_manager;
        PCStats::Device::App::ScreenStateManager  screen_state_manager;
        Stats::StatsSettings                      settings;
        Stats::UIControllers::DashboardController controller;
    };
}

TEST(DashboardController, SaysItIsSearchingBeforeAnyPc)
{
    DashboardFixture fixture;

    EXPECT_TRUE(fixture.shows("Searching for PCs\xE2\x80\xA6") );
}

TEST(DashboardController, ShowsTheFirstPcAndItsStats)
{
    DashboardFixture fixture;

    fixture.run(500);

    EXPECT_TRUE(fixture.shows("DESKTOP") );
    EXPECT_TRUE(fixture.shows("CPU cores") );
    EXPECT_TRUE(fixture.shows("Committed") );
}

TEST(DashboardController, ShowsTheChosenStat)
{
    DashboardFixture fixture;

    fixture.run                        (500);
    fixture.controller.on_stat_selected(2);
    fixture.run                        (100);

    EXPECT_TRUE(fixture.shows("1 min") );

    fixture.controller.on_graph_tapped();
    fixture.run                       (100);

    EXPECT_TRUE(fixture.shows("5 min") );

    fixture.controller.on_stat_selected(7);
    fixture.run                        (1500);

    EXPECT_TRUE(fixture.shows("chrome") );
}

TEST(DashboardController, SwitchesPcKeepingTheStat)
{
    DashboardFixture fixture;

    fixture.run                        (10000);
    fixture.controller.on_stat_selected(2);
    fixture.run                        (100);
    fixture.controller.on_host_selected(2);
    fixture.run                        (100);

    // The server may commit up to one and a half times its 128 GB.
    EXPECT_TRUE(fixture.shows("192 GB") );
}

TEST(DashboardController, TheLaptopComesAndGoes)
{
    DashboardFixture fixture;

    fixture.run(1000);
    EXPECT_EQ  (fixture.manager.get_hosts().size(), 1u);

    fixture.run(9000);
    EXPECT_EQ  (fixture.manager.get_hosts().size(), 3u);

    fixture.run(66000);
    EXPECT_EQ  (fixture.manager.get_hosts().size(), 2u);
}

TEST(DashboardController, GreysOutAPcWhoseLinkIsGone)
{
    DashboardFixture fixture;

    fixture.run(500);
    EXPECT_FALSE(fixture.shows("PC disconnected") );

    // Nothing is fed from here on, as with a lost link.
    fixture.manager.mark_host_stale(1);
    fixture.controller.tick        (fixture.now_ms += 100);

    EXPECT_TRUE(fixture.shows("PC disconnected") );
    EXPECT_TRUE(fixture.shows("CPU cores") );

    // Heard again.
    fixture.run(200);

    EXPECT_FALSE(fixture.shows("PC disconnected") );
}

TEST(DashboardController, SaysNothingAboutAnUnselectedLostPc)
{
    DashboardFixture fixture;

    fixture.run                    (10000);
    fixture.manager.mark_host_stale(3);
    fixture.controller.tick        (fixture.now_ms += 100);

    EXPECT_FALSE(fixture.shows("PC disconnected") );
}

TEST(DashboardController, BlamesTheNetworkWhenItIsGone)
{
    DashboardFixture fixture;

    fixture.set_link       (false);
    fixture.controller.tick(fixture.now_ms += 100);

    // Before any PC.
    EXPECT_TRUE (fixture.shows("Wi-Fi disconnected") );
    EXPECT_FALSE(fixture.shows("Searching for PCs\xE2\x80\xA6") );

    fixture.set_link(true);
    fixture.run     (500);
    EXPECT_FALSE    (fixture.shows("Wi-Fi disconnected") );

    // A PC that has gone silent for the same reason is not blamed.
    fixture.set_link               (false);
    fixture.manager.mark_host_stale(1);
    fixture.controller.tick        (fixture.now_ms += 1);

    EXPECT_TRUE (fixture.shows("Wi-Fi disconnected") );
    EXPECT_FALSE(fixture.shows("PC disconnected") );
}

#include <gtest/gtest.h>

#include <string>

#include "stats/mock_stats_source.h"
#include "stats/ui_controllers/dashboard_controller.h"
#include "text_recording_painter.h"

namespace Stats = PCStats::Device::Stats;

namespace
{
    struct DashboardFixture
    {
        DashboardFixture()
            :controller(source,
                        [this] { n_wifi_requests++; })
        {
            controller.on_enter();
        }

        void run(const uint32_t in_duration_ms)
        {
            for (const uint32_t end_ms = now_ms + in_duration_ms; now_ms < end_ms; now_ms += 10)
            {
                controller.collect(now_ms);
                controller.tick   (now_ms);
            }
        }

        bool shows(const std::string& in_text)
        {
            TextRecordingPainter painter;

            controller.get_screen().draw(painter);

            return painter.has_text(in_text);
        }

        Stats::MockStatsSource                    source;
        int                                       n_wifi_requests = 0;
        uint32_t                                  now_ms          = 0;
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
    fixture.controller.on_host_selected(2);
    fixture.run                        (100);

    // The server may commit up to one and a half times its 128 GB.
    EXPECT_TRUE(fixture.shows("192 GB") );
}

#include <gtest/gtest.h>

#include <string>
#include <vector>

#include "stats/ui_controllers/dashboard_controller.h"
#include "text_recording_painter.h"

namespace Protocol = PCStats::Protocol;
namespace Stats    = PCStats::Device::Stats;

namespace
{
    constexpr uint32_t STAT_COMMITTED = 3;
    constexpr uint32_t STAT_CPU_CORES = 1;
    constexpr uint32_t STAT_CPU_TOTAL = 2;
    constexpr uint32_t STAT_PROCESSES = 4;

    struct Host
    {
        float       commit_limit_gb = 0.0f;
        uint32_t    id              = 0;
        bool        is_announced    = false;
        std::string name;
    };

    Protocol::HostDescriptor make_descriptor(const Host& in_host)
    {
        Protocol::HostDescriptor result;

        result.id       = in_host.id;
        result.name     = in_host.name;
        result.stat_vec = { {{},              STAT_CPU_CORES, Protocol::StatKind::BARS,  100.0f,                "CPU cores", "%"},
                            {{""},            STAT_CPU_TOTAL, Protocol::StatKind::GRAPH, 100.0f,                "CPU total", "%"},
                            {{""},            STAT_COMMITTED, Protocol::StatKind::GRAPH, in_host.commit_limit_gb, "Committed", "GB"},
                            {{"CPU %", "MB"}, STAT_PROCESSES, Protocol::StatKind::TABLE, 0.0f,                  "Processes", ""} };

        return result;
    }

    struct DashboardFixture
    {
        DashboardFixture()
            :manager   ([this] { return now_ms; },
                        Stats::UIViews::DashboardView::N_GRAPH_COLUMNS),
             controller(manager,
                        network_state_manager,
                        screen_state_manager,
                        settings,
                        [this] { n_wifi_requests++; })
        {
            set_link           (true);
            controller.on_enter();
        }

        void add_sample(const Host&                in_host,
                        const uint32_t             in_stat_id,
                        const Protocol::StringVec& in_row_name_vec,
                        const Protocol::ValueVec&  in_value_vec)
        {
            Protocol::StatSample sample;

            sample.host_id      = in_host.id;
            sample.row_name_vec = in_row_name_vec;
            sample.stat_id      = in_stat_id;
            sample.value_vec    = in_value_vec;

            manager.add_sample(sample);
        }

        // Announces the PC the first time, then reports one reading of every stat.
        void feed(Host* inout_host_ptr)
        {
            const float committed_gb = inout_host_ptr->commit_limit_gb / 2.0f;

            if (inout_host_ptr->is_announced == false)
            {
                manager.announce_host(make_descriptor(*inout_host_ptr) );

                inout_host_ptr->is_announced = true;
            }

            add_sample(*inout_host_ptr,
                       STAT_CPU_CORES,
                       {},
                       {40.0f, 20.0f, 60.0f, 10.0f});
            add_sample(*inout_host_ptr,
                       STAT_CPU_TOTAL,
                       {},
                       {32.0f});
            add_sample(*inout_host_ptr,
                       STAT_COMMITTED,
                       {},
                       {committed_gb});
            add_sample(*inout_host_ptr,
                       STAT_PROCESSES,
                       {"chrome", "code"},
                       {12.0f, 800.0f, 3.0f, 450.0f});
        }

        void set_link(const bool in_is_up)
        {
            network_state_manager.set_link(in_is_up, {});
        }

        // The PCs are fed here rather than by threads, so that runs repeat exactly.
        void run(const uint32_t in_duration_ms)
        {
            for (const uint32_t end_ms = now_ms + in_duration_ms; now_ms < end_ms; now_ms += 10)
            {
                for (Host& host : host_vec)
                {
                    feed(&host);
                }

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
        // The server may commit up to one and a half times its 128 GB.
        std::vector<Host>                         host_vec        = { {48.0f,  1, false, "DESKTOP"},
                                                                      {24.0f,  2, false, "LAPTOP"},
                                                                      {192.0f, 3, false, "SERVER"} };
        Stats::HostDataManager                    manager;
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

    fixture.controller.on_stat_selected(3);
    fixture.run                        (1500);

    EXPECT_TRUE(fixture.shows("chrome") );
}

TEST(DashboardController, SwitchesPcKeepingTheStat)
{
    DashboardFixture fixture;

    fixture.run                        (500);
    fixture.controller.on_stat_selected(2);
    fixture.run                        (100);
    fixture.controller.on_host_selected(2);
    fixture.run                        (100);

    EXPECT_TRUE(fixture.shows("192 GB") );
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

    fixture.run                    (500);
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

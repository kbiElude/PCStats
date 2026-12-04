#include <gtest/gtest.h>

#include <cmath>

#include "stats/frame_pacer.h"
#include "stats/host_registry.h"
#include "stats/mock_stats_source.h"
#include "stats/sample_aggregator.h"
#include "stats/series_history.h"
#include "stats/stats_settings.h"
#include "stats/utils.h"

namespace Stats = PCStats::Device::Stats;

namespace
{
    constexpr Stats::GraphSpan SPAN = Stats::GraphSpan::TEN_SECONDS;

    Stats::StatsUpdate make_announcement(const uint32_t in_host_id)
    {
        Stats::HostDescriptor host;
        Stats::StatsUpdate    update;

        host.id       = in_host_id;
        host.name     = "PC";
        host.stat_vec = { {{""}, 1, Stats::StatKind::GRAPH, 100.0f, "Load", "%"} };

        update.host_vec.push_back(host);

        return update;
    }
}

TEST(SeriesHistory, KeepsThePeakOfAColumn)
{
    Stats::SeriesHistory history(1);
    const uint32_t       column_ms = Stats::SeriesHistory::get_column_duration_ms(SPAN);

    history.add(10 * column_ms,     {20.0f});
    history.add(10 * column_ms + 1, {70.0f});
    history.add(10 * column_ms + 2, {30.0f});

    ASSERT_EQ(history.get_n_columns(SPAN),     1u);
    EXPECT_EQ(history.get_value    (SPAN, 0, 0), 70.0f);
}

TEST(SeriesHistory, ScrollsOnceFull)
{
    Stats::SeriesHistory history(1);
    const uint32_t       column_ms = Stats::SeriesHistory::get_column_duration_ms(SPAN);
    const uint32_t       n_added   = Stats::SeriesHistory::N_COLUMNS + 5;

    for (uint32_t n_column = 0; n_column < n_added; n_column++)
    {
        history.add(n_column * column_ms, {static_cast<float>(n_column)});
    }

    ASSERT_EQ(history.get_n_columns(SPAN), Stats::SeriesHistory::N_COLUMNS + 0);
    EXPECT_EQ(history.get_value(SPAN, 0, 0),                                   5.0f);
    EXPECT_EQ(history.get_value(SPAN, Stats::SeriesHistory::N_COLUMNS - 1, 0), static_cast<float>(n_added - 1) );
}

TEST(SeriesHistory, BridgesShortSilenceAndShowsLongOne)
{
    Stats::SeriesHistory history(1);
    const uint32_t       column_ms = Stats::SeriesHistory::get_column_duration_ms(SPAN);

    history.add(0,             {40.0f});
    history.add(3 * column_ms, {50.0f});

    ASSERT_EQ(history.get_n_columns(SPAN),       4u);
    EXPECT_EQ(history.get_value    (SPAN, 2, 0), 40.0f);

    history.add(5000, {60.0f});

    EXPECT_TRUE(std::isnan(history.get_value(SPAN, history.get_n_columns(SPAN) - 2, 0) ) );
}

TEST(HostRegistry, GreysThenForgetsASilentPc)
{
    Stats::HostRegistry registry;

    registry.apply  (make_announcement(1), 0);
    registry.refresh(Stats::HostRegistry::STALE_MS, 0);

    ASSERT_EQ  (registry.get_hosts().size(), 1u);
    EXPECT_TRUE(registry.get_hosts()[0].is_stale);

    registry.refresh(Stats::HostRegistry::REMOVAL_MS, 0);

    EXPECT_TRUE(registry.get_hosts().empty() );
}

TEST(HostRegistry, KeepsTheSelectedPcAndRevivesIt)
{
    Stats::HostRegistry registry;

    registry.apply  (make_announcement(1), 0);
    registry.refresh(Stats::HostRegistry::REMOVAL_MS, 1);

    ASSERT_EQ(registry.get_hosts().size(), 1u);

    registry.apply(make_announcement(1), Stats::HostRegistry::REMOVAL_MS + 1);

    EXPECT_FALSE(registry.get_hosts()[0].is_stale);
}

TEST(HostRegistry, IgnoresSamplesNobodyAnnounced)
{
    Stats::HostRegistry registry;
    Stats::StatsUpdate  update = make_announcement(1);

    update.sample_vec.push_back({1, {}, 1, {5.0f}});
    update.sample_vec.push_back({1, {}, 9, {5.0f}});
    update.sample_vec.push_back({2, {}, 1, {5.0f}});

    registry.apply(update, 0);

    EXPECT_NE(registry.find_history_ptr(1, 1), nullptr);
    EXPECT_EQ(registry.find_latest_ptr (1, 9), nullptr);
    EXPECT_EQ(registry.find_latest_ptr (2, 1), nullptr);
}

TEST(SampleAggregator, GivesAverageAndPeak)
{
    Stats::SampleAggregator aggregator;
    Stats::ValueVec         average_vec;
    Stats::ValueVec         peak_vec;

    aggregator.add({10.0f});
    aggregator.add({90.0f});
    aggregator.add({20.0f});

    ASSERT_TRUE (aggregator.take(&average_vec, &peak_vec) );
    EXPECT_EQ   (average_vec[0], 40.0f);
    EXPECT_EQ   (peak_vec[0],    90.0f);
    EXPECT_FALSE(aggregator.take(&average_vec, &peak_vec) );
}

TEST(FramePacer, KeepsTheRateAndSkipsMissedFrames)
{
    Stats::FramePacer pacer;
    uint32_t          n_frames = 0;

    pacer.set_rate(20);

    for (uint32_t now_ms = 0; now_ms < 1000; now_ms++)
    {
        n_frames += pacer.is_frame_due(now_ms) ? 1 : 0;
    }

    EXPECT_EQ   (n_frames, 20u);
    EXPECT_TRUE (pacer.is_frame_due(5000) );
    EXPECT_FALSE(pacer.is_frame_due(5001) );
}

TEST(StatsSettings, KeepsRatesInRange)
{
    Stats::StatsSettings settings;

    settings.set_draw_rate_hz  (1);
    settings.set_sample_rate_hz(500);

    EXPECT_EQ(settings.get_draw_rate_hz  (), Stats::StatsSettings::MIN_RATE_HZ + 0);
    EXPECT_EQ(settings.get_sample_rate_hz(), Stats::StatsSettings::MAX_RATE_HZ + 0);
}

TEST(StatsUtils, FormatsValuesAndPicksCeilings)
{
    EXPECT_EQ(Stats::Utils::format_value    (42.4f,  "%"),  "42 %");
    EXPECT_EQ(Stats::Utils::format_value    (19.25f, "GB"), "19.2 GB");
    EXPECT_EQ(Stats::Utils::get_nice_ceiling(0.2f),         1.0f);
    EXPECT_EQ(Stats::Utils::get_nice_ceiling(37.0f),        50.0f);
    EXPECT_EQ(Stats::Utils::get_nice_ceiling(100.0f),       100.0f);
}

TEST(MockStatsSource, BringsPcsAndTakesOneAway)
{
    Stats::HostRegistry    registry;
    Stats::MockStatsSource source;
    size_t                 n_hosts_early = 0;
    size_t                 n_hosts_later = 0;
    size_t                 n_hosts_gone  = 0;

    for (uint32_t now_ms = 0; now_ms <= 80000; now_ms += 33)
    {
        Stats::StatsUpdate update;

        source.poll     (now_ms, &update);
        registry.apply  (update, now_ms);
        registry.refresh(now_ms, 1);

        if (now_ms == 990)
        {
            n_hosts_early = registry.get_hosts().size();
        }

        if (now_ms == 9900)
        {
            n_hosts_later = registry.get_hosts().size();
        }

        if (now_ms == 75900)
        {
            n_hosts_gone = registry.get_hosts().size();
        }
    }

    EXPECT_EQ(n_hosts_early, 1u);
    EXPECT_EQ(n_hosts_later, 3u);
    EXPECT_EQ(n_hosts_gone,  2u);
}

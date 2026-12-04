#include <gtest/gtest.h>

#include <cmath>

#include "stats/frame_pacer.h"
#include "app/screen_state_manager.h"
#include "stats/sample_aggregator.h"
#include "stats/series_history.h"
#include "stats/stats_settings.h"
#include "stats/utils.h"

namespace Protocol = PCStats::Protocol;
namespace Stats = PCStats::Device::Stats;

namespace
{
    constexpr uint32_t         N_COLUMNS = 220;
    constexpr Stats::GraphSpan SPAN      = Stats::GraphSpan::TEN_SECONDS;
}

TEST(SeriesHistory, KeepsThePeakOfAColumn)
{
    Stats::SeriesHistory history(1, N_COLUMNS);
    const uint32_t       column_ms = history.get_column_duration_ms(SPAN);

    history.add(10 * column_ms,     {20.0f});
    history.add(10 * column_ms + 1, {70.0f});
    history.add(10 * column_ms + 2, {30.0f});

    ASSERT_EQ(history.get_n_columns(SPAN),     1u);
    EXPECT_EQ(history.get_value    (SPAN, 0, 0), 70.0f);
}

TEST(SeriesHistory, ScrollsOnceFull)
{
    Stats::SeriesHistory history(1, N_COLUMNS);
    const uint32_t       column_ms = history.get_column_duration_ms(SPAN);
    const uint32_t       n_added   = N_COLUMNS + 5;

    for (uint32_t n_column = 0; n_column < n_added; n_column++)
    {
        history.add(n_column * column_ms, {static_cast<float>(n_column)});
    }

    ASSERT_EQ(history.get_n_columns(SPAN), N_COLUMNS);
    EXPECT_EQ(history.get_value(SPAN, 0, 0),                                   5.0f);
    EXPECT_EQ(history.get_value(SPAN, N_COLUMNS - 1, 0), static_cast<float>(n_added - 1) );
}

TEST(SeriesHistory, BridgesShortSilenceAndShowsLongOne)
{
    Stats::SeriesHistory history(1, N_COLUMNS);
    const uint32_t       column_ms = history.get_column_duration_ms(SPAN);

    history.add(0,             {40.0f});
    history.add(3 * column_ms, {50.0f});

    ASSERT_EQ(history.get_n_columns(SPAN),       4u);
    EXPECT_EQ(history.get_value    (SPAN, 2, 0), 40.0f);

    history.add(5000, {60.0f});

    EXPECT_TRUE(std::isnan(history.get_value(SPAN, history.get_n_columns(SPAN) - 2, 0) ) );
}

TEST(ScreenStateManager, FallsBackToWhatExists)
{
    PCStats::Device::App::ScreenStateManager manager;
    Stats::HostRecord                        record;

    record.descriptor.id       = 4;
    record.descriptor.stat_vec = { {{""}, 7, Protocol::StatKind::GRAPH, 100.0f, "Load", "%"} };

    EXPECT_FALSE(manager.keep_valid({}) );
    EXPECT_TRUE (manager.keep_valid({record}) );
    EXPECT_EQ   (manager.get_host_id(), 4u);
    EXPECT_EQ   (manager.get_stat_id(), 7u);

    manager.select_host(9);

    EXPECT_TRUE(manager.keep_valid({record}) );
    EXPECT_EQ  (manager.get_host_id(), 4u);
}

TEST(ScreenStateManager, StepsThroughTheSpans)
{
    PCStats::Device::App::ScreenStateManager manager;

    EXPECT_EQ(manager.get_graph_span(), Stats::GraphSpan::ONE_MINUTE);

    manager.cycle_graph_span();
    EXPECT_EQ(manager.get_graph_span(), Stats::GraphSpan::FIVE_MINUTES);

    manager.cycle_graph_span();
    EXPECT_EQ(manager.get_graph_span(), Stats::GraphSpan::TEN_SECONDS);
}

TEST(SampleAggregator, GivesAverageAndPeak)
{
    Stats::SampleAggregator aggregator;
    Protocol::ValueVec         average_vec;
    Protocol::ValueVec         peak_vec;

    aggregator.add({10.0f});
    aggregator.add({90.0f});
    aggregator.add({20.0f});

    ASSERT_TRUE (aggregator.read_and_reset(&average_vec, &peak_vec) );
    EXPECT_EQ   (average_vec[0], 40.0f);
    EXPECT_EQ   (peak_vec[0],    90.0f);
    EXPECT_FALSE(aggregator.read_and_reset(&average_vec, &peak_vec) );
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

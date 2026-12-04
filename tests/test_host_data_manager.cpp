#include <gtest/gtest.h>

#include <atomic>
#include <chrono>
#include <thread>

#include "stats/data_connection_handler.h"
#include "stats/host_data_manager.h"
#include "stats/mock_data_connection.h"

namespace Protocol = PCStats::Protocol;
namespace Stats = PCStats::Device::Stats;

namespace
{
    constexpr uint32_t N_COLUMNS = 220;
    constexpr uint32_t N_ROUNDS  = 3000;
    constexpr uint32_t STAT_BARS = 1;
    constexpr uint32_t STAT_LINE = 2;

    Protocol::HostDescriptor make_descriptor(const uint32_t in_host_id)
    {
        Protocol::HostDescriptor result;

        result.id       = in_host_id;
        result.name     = "PC";
        result.stat_vec = { {{},   STAT_BARS, Protocol::StatKind::BARS,  100.0f, "Cores", "%"},
                            {{""}, STAT_LINE, Protocol::StatKind::GRAPH, 100.0f, "Load",  "%"} };

        return result;
    }

    struct ManagerFixture
    {
        ManagerFixture()
            :manager([this] { return now_ms.load(); },
                     N_COLUMNS)
        {
        }

        std::atomic<uint32_t>  now_ms{0};
        Stats::HostDataManager manager;
    };
}

TEST(HostDataManager, GreysThenForgetsASilentHost)
{
    ManagerFixture fixture;

    fixture.manager.announce_host(make_descriptor(1) );

    fixture.now_ms = Stats::HostDataManager::STALE_MS;
    fixture.manager.refresh();

    ASSERT_EQ  (fixture.manager.get_hosts().size(), 1u);
    EXPECT_TRUE(fixture.manager.get_hosts()[0].is_stale);

    fixture.now_ms = Stats::HostDataManager::REMOVAL_MS;
    fixture.manager.refresh();

    EXPECT_TRUE(fixture.manager.get_hosts().empty() );
}

TEST(HostDataManager, KeepsThePinnedHostAndRevivesIt)
{
    ManagerFixture fixture;

    fixture.manager.announce_host(make_descriptor(1) );
    fixture.manager.pin_host     (1);

    fixture.now_ms = Stats::HostDataManager::REMOVAL_MS;
    fixture.manager.refresh();

    ASSERT_EQ(fixture.manager.get_hosts().size(), 1u);

    fixture.manager.announce_host(make_descriptor(1) );

    EXPECT_FALSE(fixture.manager.get_hosts()[0].is_stale);
}

TEST(HostDataManager, IgnoresSamplesNobodyAnnounced)
{
    ManagerFixture    fixture;
    Protocol::StatSample sample;

    fixture.manager.announce_host(make_descriptor(1) );
    fixture.manager.add_sample   ({1, {}, STAT_LINE, {5.0f}});
    fixture.manager.add_sample   ({1, {}, 9,         {5.0f}});
    fixture.manager.add_sample   ({2, {}, STAT_LINE, {5.0f}});

    EXPECT_TRUE (fixture.manager.get_latest(1, STAT_LINE, &sample) );
    EXPECT_FALSE(fixture.manager.get_latest(1, 9,         &sample) );
    EXPECT_FALSE(fixture.manager.get_latest(2, STAT_LINE, &sample) );
}

TEST(HostDataManager, ReadingAFrameResetsIt)
{
    ManagerFixture  fixture;
    Protocol::ValueVec average_vec;
    Protocol::ValueVec peak_vec;

    fixture.manager.announce_host(make_descriptor(1) );
    fixture.manager.add_sample   ({1, {}, STAT_BARS, {10.0f}});
    fixture.manager.add_sample   ({1, {}, STAT_BARS, {30.0f}});

    ASSERT_TRUE (fixture.manager.read_and_reset_frame(1, STAT_BARS, &average_vec, &peak_vec) );
    EXPECT_EQ   (average_vec[0], 20.0f);
    EXPECT_EQ   (peak_vec[0],    30.0f);
    EXPECT_FALSE(fixture.manager.read_and_reset_frame(1, STAT_BARS, &average_vec, &peak_vec) );
    EXPECT_EQ   (fixture.manager.get_data_serial(1, STAT_BARS), 2u);
}

TEST(HostDataManager, HandsOutGraphsPerChannel)
{
    ManagerFixture          fixture;
    Stats::ChannelValuesVec channel_vec;

    fixture.manager.announce_host(make_descriptor(1) );
    fixture.manager.add_sample   ({1, {}, STAT_LINE, {5.0f}});

    ASSERT_TRUE (fixture.manager.get_graph(1, STAT_LINE, Stats::GraphSpan::ONE_MINUTE, &channel_vec) );
    ASSERT_EQ   (channel_vec.size(),    1u);
    EXPECT_EQ   (channel_vec[0].back(), 5.0f);
    EXPECT_FALSE(fixture.manager.get_graph(1, STAT_BARS, Stats::GraphSpan::ONE_MINUTE, &channel_vec) );
}

TEST(HostDataManager, SurvivesWritersAndAReaderAtOnce)
{
    constexpr uint32_t N_WRITERS = 3;

    ManagerFixture           fixture;
    std::vector<std::thread> writer_vec;
    std::atomic<uint32_t>    n_finished{0};

    for (uint32_t host_id = 1; host_id <= N_WRITERS; host_id++)
    {
        writer_vec.emplace_back([&fixture, &n_finished, host_id]
        {
            for (uint32_t n_round = 0; n_round < N_ROUNDS; n_round++)
            {
                fixture.manager.announce_host(make_descriptor(host_id) );
                fixture.manager.add_sample   ({host_id, {}, STAT_BARS, {1.0f, 2.0f}});
                fixture.manager.add_sample   ({host_id, {}, STAT_LINE, {3.0f}});
            }

            n_finished++;
        });
    }

    while (n_finished < N_WRITERS)
    {
        Stats::ChannelValuesVec channel_vec;
        Protocol::ValueVec         average_vec;
        Protocol::ValueVec         peak_vec;

        // Long jumps make hosts expire while they are being written.
        fixture.now_ms += 700;
        fixture.manager.refresh();

        for (const Stats::HostRecord& record : fixture.manager.get_hosts() )
        {
            const bool has_graph = fixture.manager.get_graph(record.descriptor.id,
                                                             STAT_LINE,
                                                             Stats::GraphSpan::TEN_SECONDS,
                                                             &channel_vec);
            const bool has_frame = fixture.manager.read_and_reset_frame(record.descriptor.id,
                                                                        STAT_BARS,
                                                                        &average_vec,
                                                                        &peak_vec);

            if (has_graph)
            {
                EXPECT_EQ(channel_vec.size(), 1u);
            }

            if (has_frame)
            {
                EXPECT_EQ(peak_vec[1], 2.0f);
            }
        }
    }

    for (std::thread& writer : writer_vec)
    {
        writer.join();
    }
}

TEST(DataConnectionHandler, FeedsTheManagerUntilStopped)
{
    const auto clock_func = []
    {
        return static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch() ).count() );
    };

    Stats::HostDataManager       manager   (clock_func, N_COLUMNS);
    Stats::MockDataConnection    connection(manager, Stats::MockHost::DESKTOP);
    Stats::DataConnectionHandler handler   (connection, clock_func);

    handler.start();
    handler.start();

    for (uint32_t n_wait = 0; n_wait < 200 && manager.get_data_serial(1, STAT_BARS) < 3; n_wait++)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10) );
    }

    handler.stop();

    const uint32_t serial_after_stop = manager.get_data_serial(1, STAT_BARS);

    std::this_thread::sleep_for(std::chrono::milliseconds(100) );

    EXPECT_GE(serial_after_stop,                       3u);
    EXPECT_EQ(manager.get_data_serial(1, STAT_BARS), serial_after_stop);
}

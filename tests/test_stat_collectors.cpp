#include <gtest/gtest.h>

#include <winsock2.h>
#include <windows.h>

#include <atomic>
#include <algorithm>
#include <chrono>
#include <string>
#include <thread>

#include "protocol/message_encoder.h"
#include "win64/agent/cpu_usage_collector.h"
#include "win64/agent/disk_throughput_collector.h"
#include "win64/agent/gpu_usage_collector.h"
#include "win64/agent/host_stats_collector.h"
#include "win64/agent/memory_usage_collector.h"
#include "win64/agent/network_throughput_collector.h"
#include "win64/agent/process_list_collector.h"
#include "win64/agent/utils.h"

namespace Agent    = PCStats::Win64::Agent;
namespace Protocol = PCStats::Protocol;

TEST(CpuUsageCollector, ReportsALoadPerLogicalProcessor)
{
    Agent::CpuUsageCollector collector;
    Agent::StatSampleVec     sample_vec;
    std::atomic<bool>        is_stopping{false};

    std::thread busy_thread([&is_stopping]
    {
        while (is_stopping == false)
        {
        }
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(100) );
    collector.collect          (&sample_vec);

    is_stopping = true;
    busy_thread.join();

    ASSERT_EQ(sample_vec.size(),              2u);
    ASSERT_EQ(sample_vec[0].value_vec.size(), GetActiveProcessorCount(ALL_PROCESSOR_GROUPS) );

    for (const float load : sample_vec[0].value_vec)
    {
        EXPECT_GE(load, 0.0f);
        EXPECT_LE(load, 100.0f);
    }

    // At least the share of the one busy thread.
    EXPECT_GT(sample_vec[1].value_vec[0], 50.0f / static_cast<float>(sample_vec[0].value_vec.size() ) );
}

TEST(MemoryUsageCollector, ReportsAmountsWithinTheirLimits)
{
    Agent::MemoryUsageCollector collector;
    Protocol::StatDescriptorVec stat_vec;
    Agent::StatSampleVec        sample_vec;

    collector.append_descriptors(&stat_vec);
    collector.collect           (&sample_vec);

    ASSERT_EQ(stat_vec.size(),   2u);
    ASSERT_EQ(sample_vec.size(), 2u);

    for (size_t n_stat = 0; n_stat < sample_vec.size(); n_stat++)
    {
        EXPECT_GT(sample_vec[n_stat].value_vec[0], 0.0f);
        EXPECT_LE(sample_vec[n_stat].value_vec[0], stat_vec[n_stat].max_value);
    }
}

TEST(HostStatsCollector, DescribesAPcTheProtocolCanCarry)
{
    Agent::HostStatsCollector collector(/* in_is_process_list_enabled */ true);
    Protocol::HostDescriptor  descriptor;
    Agent::StatSampleVec      sample_vec;
    Protocol::ByteVec         frame;

    collector.describe(&descriptor);
    collector.collect (&sample_vec);

    EXPECT_NE  (descriptor.id, 0u);
    EXPECT_TRUE(Protocol::MessageEncoder::encode_announce(descriptor, &frame) );

    for (const Protocol::StatSample& sample : sample_vec)
    {
        EXPECT_EQ  (sample.host_id, descriptor.id);
        EXPECT_TRUE(Protocol::MessageEncoder::encode_sample(sample, &frame) );
    }
}

namespace
{
    // Two devices whose counts the test sets.
    class FakeThroughputCollector : public Agent::ThroughputCollectorBase
    {
    public:
        FakeThroughputCollector()
            :ThroughputCollectorBase(Agent::StatId::DISK, "Disk", "Read", "Write")
        {
        }

        Agent::TransferCountMap count_map;

    protected:
        Agent::TransferCountMap read_counts() override
        {
            return count_map;
        }
    };

    float collect_incoming(FakeThroughputCollector& in_collector)
    {
        Agent::StatSampleVec sample_vec;

        std::this_thread::sleep_for(std::chrono::milliseconds(20) );
        in_collector.collect       (&sample_vec);

        return sample_vec.empty() ? -1.0f : sample_vec[0].value_vec[0];
    }
}

TEST(ThroughputCollectorBase, CountsOnlyWhatDevicesSeenBeforeHaveMoved)
{
    constexpr uint64_t LOTS = 1ull << 40;

    FakeThroughputCollector collector;

    collector.count_map = {{0, {1000, 0}}};
    EXPECT_EQ(collect_incoming(collector), -1.0f);
    EXPECT_EQ(collect_incoming(collector), 0.0f);

    // A new device brings its whole past along.
    collector.count_map[1] = {LOTS, 0};
    EXPECT_EQ(collect_incoming(collector), 0.0f);

    collector.count_map[0].n_incoming_bytes += 1024 * 1024;

    const float rate = collect_incoming(collector);

    // One MB in at least 20 ms.
    EXPECT_GT(rate, 1.0f);
    EXPECT_LE(rate, 50.0f);

    // Counts which start over.
    collector.count_map = {{0, {0, 0}}, {1, {LOTS, 0}}};
    EXPECT_EQ(collect_incoming(collector), 0.0f);
}

TEST(DiskThroughputCollector, ReportsReadingAndWriting)
{
    Agent::DiskThroughputCollector collector;
    Agent::StatSampleVec           sample_vec;

    collector.collect          (&sample_vec);
    std::this_thread::sleep_for(std::chrono::milliseconds(50) );
    collector.collect          (&sample_vec);

    ASSERT_EQ(sample_vec.size(),              1u);
    ASSERT_EQ(sample_vec[0].value_vec.size(), 2u);
    EXPECT_GE(sample_vec[0].value_vec[0],     0.0f);
}

TEST(NetworkThroughputCollector, ReportsDownAndUp)
{
    Agent::NetworkThroughputCollector collector;
    Agent::StatSampleVec              sample_vec;

    collector.collect          (&sample_vec);
    std::this_thread::sleep_for(std::chrono::milliseconds(50) );
    collector.collect          (&sample_vec);

    ASSERT_EQ(sample_vec.size(),              1u);
    ASSERT_EQ(sample_vec[0].value_vec.size(), 2u);
    EXPECT_GE(sample_vec[0].value_vec[1],     0.0f);
}

TEST(GpuUsageCollector, ReportsWithinItsLimitsIfThereIsACard)
{
    Agent::GpuUsageCollector    collector;
    Protocol::StatDescriptorVec stat_vec;
    Agent::StatSampleVec        sample_vec;

    collector.append_descriptors(&stat_vec);

    if (stat_vec.empty() )
    {
        GTEST_SKIP() << "no graphics card";
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(50) );
    collector.collect          (&sample_vec);

    ASSERT_EQ(stat_vec.size(),   2u);
    ASSERT_EQ(sample_vec.size(), 2u);
    EXPECT_GE(sample_vec[0].value_vec[0], 0.0f);
    EXPECT_LE(sample_vec[0].value_vec[0], 100.0f);
    EXPECT_GT(sample_vec[1].value_vec[0], 0.0f);
    EXPECT_LE(sample_vec[1].value_vec[0], stat_vec[1].max_value);
}

TEST(ProcessListCollector, ListsTheBusiestPrograms)
{
    Agent::ProcessListCollector collector;
    Agent::StatSampleVec        sample_vec;
    std::atomic<bool>           is_stopping{false};

    // Two busy threads, to stand out on a quiet PC.
    const auto spin_func = [&is_stopping]
    {
        while (is_stopping == false)
        {
        }
    };

    std::thread first (spin_func);
    std::thread second(spin_func);

    std::this_thread::sleep_for(std::chrono::milliseconds(500) );
    collector.collect          (&sample_vec);

    is_stopping = true;
    first.join ();
    second.join();

    ASSERT_EQ(sample_vec.size(), 1u);

    const Protocol::StatSample& sample = sample_vec[0];
    const auto                  own    = std::find(sample.row_name_vec.begin(), sample.row_name_vec.end(), "PCStatsTests");

    ASSERT_LE(sample.row_name_vec.size(), Agent::ProcessListCollector::N_ROWS);
    ASSERT_EQ(sample.value_vec.size(),    sample.row_name_vec.size() * 2);
    ASSERT_NE(own,                        sample.row_name_vec.end() );

    const size_t n_row = static_cast<size_t>(own - sample.row_name_vec.begin() );

    EXPECT_GT(sample.value_vec[n_row * 2],     0.0f);
    EXPECT_GT(sample.value_vec[n_row * 2 + 1], 0.5f);
}

TEST(HostStatsCollector, LeavesTheProcessListOutOnRequest)
{
    Agent::HostStatsCollector collector(/* in_is_process_list_enabled */ false);
    Protocol::HostDescriptor  descriptor;

    collector.describe(&descriptor);

    for (const Protocol::StatDescriptor& stat : descriptor.stat_vec)
    {
        EXPECT_NE(stat.kind, Protocol::StatKind::TABLE);
    }
}

TEST(Utils, NamesAProgramWithoutItsExtension)
{
    EXPECT_EQ(Agent::Utils::get_program_name(L"devenv.EXE", 10), "devenv");
    EXPECT_EQ(Agent::Utils::get_program_name(L"System", 6),      "System");
}

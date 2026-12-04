#include <gtest/gtest.h>

#include <winsock2.h>
#include <windows.h>

#include <atomic>
#include <chrono>
#include <thread>

#include "protocol/message_encoder.h"
#include "win64/agent/cpu_usage_collector.h"
#include "win64/agent/host_stats_collector.h"
#include "win64/agent/memory_usage_collector.h"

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
    Agent::HostStatsCollector collector;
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

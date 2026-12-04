#pragma once

#include <chrono>
#include <cstdint>
#include <vector>

#include "throughput_collector_base.h"

namespace PCStats::Win64::Agent
{
    // Download and upload rates of the network hardware that is connected. Virtual interfaces would count the same
    // bytes again.
    class NetworkThroughputCollector : public ThroughputCollectorBase
    {
    public:
        NetworkThroughputCollector();

    protected:
        TransferCountMap read_counts() override;

    private:
        typedef std::vector<uint64_t> InterfaceIdVec;

        static InterfaceIdVec find_interfaces();

        InterfaceIdVec                        m_interface_id_vec;
        std::chrono::steady_clock::time_point m_next_search;
    };
}

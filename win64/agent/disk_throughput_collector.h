#pragma once

#include "throughput_collector_base.h"

namespace PCStats::Win64::Agent
{
    // Read and write rates of all physical disks together.
    class DiskThroughputCollector : public ThroughputCollectorBase
    {
    public:
        DiskThroughputCollector();

    protected:
        TransferCountMap read_counts() override;
    };
}

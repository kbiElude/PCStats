#pragma once

#include "types.h"

namespace PCStats::Device::Stats
{
    // Where connections put what they receive from hosts. May be called from any thread.
    class IHostDataSink
    {
    public:
        virtual ~IHostDataSink() = default;

        // Ignored unless the host and the stat have been announced.
        virtual void add_sample   (const StatSample&     in_sample)     = 0;
        virtual void announce_host(const HostDescriptor& in_descriptor) = 0;
    };
}

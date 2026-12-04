#pragma once

#include <cstdint>

namespace PCStats::Device::Stats
{
    // A connection to a host, which writes what it receives into an IHostDataSink.
    class IDataConnection
    {
    public:
        virtual ~IDataConnection() = default;

        // Tells the host how often to send. May be called while another thread ticks.
        virtual void set_sample_rate(const uint32_t in_rate_hz) = 0;
        // Passes on what arrived since the last call; does not wait.
        virtual void tick(const uint32_t in_now_ms) = 0;
    };
}

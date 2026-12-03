#pragma once

#include <cstdint>

namespace PCStats::Device::Mockup
{
    struct SampleNetwork
    {
        bool        is_secured    = false;
        uint32_t    n_signal_bars = 0;
        const char* name_ptr      = nullptr;
    };
}

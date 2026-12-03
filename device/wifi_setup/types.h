#pragma once

#include <functional>

#include "../net/types.h"

namespace PCStats::Device::WifiSetup
{
    typedef std::function<void(const Net::WifiNetwork& in_network)> NetworkChosenFunc;
}

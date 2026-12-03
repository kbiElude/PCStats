#pragma once

#include <functional>

#include "../types.h"

namespace PCStats::Device::Wifi::UIControllers
{
    typedef std::function<void(const Wifi::WifiNetwork& in_network)> NetworkChosenFunc;
}

#pragma once

#include <functional>
#include <string>

#include "../types.h"

namespace PCStats::Device::Wifi::UIControllers
{
    typedef std::function<void(const Wifi::WifiConnectionOutcome& in_outcome)> ConnectionEndedFunc;

    typedef std::function<void(const Wifi::WifiCredentials& in_credentials)> CredentialsFunc;

    typedef std::function<void(const Wifi::WifiNetwork& in_network,
                               const std::string&       in_password)> JoinRequestedFunc;

    typedef std::function<void(const Wifi::WifiNetwork& in_network)> NetworkChosenFunc;
}

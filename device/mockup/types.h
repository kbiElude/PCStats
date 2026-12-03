#pragma once

namespace PCStats::Device::Mockup
{
    // In flow order: the values index the browser's screens and the remote commands.
    enum class MockupScreen
    {
        NETWORK_LIST,
        PASSWORD,
        CONNECTING,
        SUCCESS,
        FAILURE
    };
}

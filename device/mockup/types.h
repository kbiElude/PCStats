#pragma once

namespace PCStats::Device::Mockup
{
    // In flow order: the values index the browser's screens.
    enum class MockupScreen
    {
        PASSWORD,
        CONNECTING,
        SUCCESS,
        FAILURE
    };
}

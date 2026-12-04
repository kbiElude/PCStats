#pragma once

namespace PCStats::Device::Wifi::UIViews
{
    // What the user can ask of the connection result window.
    class IConnectionResultViewListener
    {
    public:
        virtual ~IConnectionResultViewListener() = default;

        virtual void on_change_network_requested() = 0;
        // Offered after a success.
        virtual void on_done_requested() = 0;
        // The button offered after a failure: retrying, or editing the password.
        virtual void on_remedy_requested() = 0;
    };
}

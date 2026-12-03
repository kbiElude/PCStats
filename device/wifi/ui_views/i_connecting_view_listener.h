#pragma once

namespace PCStats::Device::Wifi::UIViews
{
    // What the user can ask of the connecting window.
    class IConnectingViewListener
    {
    public:
        virtual ~IConnectingViewListener() = default;

        virtual void on_cancel_requested() = 0;
    };
}

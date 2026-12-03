#pragma once

namespace PCStats::Device::Wifi::UIViews
{
    // What the user can ask of the password window.
    class IPasswordViewListener
    {
    public:
        virtual ~IPasswordViewListener() = default;

        virtual void on_back_requested    ()                        = 0;
        virtual void on_character_typed   (const char in_character) = 0;
        virtual void on_delete_requested  ()                        = 0;
        virtual void on_join_requested    ()                        = 0;
        virtual void on_shift_tapped      ()                        = 0;
        virtual void on_symbol_page_tapped()                        = 0;
        virtual void on_symbols_tapped    ()                        = 0;
        virtual void on_visibility_toggled()                        = 0;
    };
}

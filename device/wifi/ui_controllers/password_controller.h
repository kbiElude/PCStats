#pragma once

#include <string>

#include "../../app/i_window_controller.h"
#include "../../ui/widgets/keyboard_state.h"
#include "../ui_views/i_password_view_listener.h"
#include "../ui_views/password_view.h"
#include "types.h"

namespace PCStats::Device::Wifi::UIControllers
{
    // Drives the password window: collects the password of one network and asks to join it.
    class PasswordController : public App::IWindowController,
                               public UIViews::IPasswordViewListener
    {
    public:
        PasswordController(const UI::Widgets::ActionFunc& in_on_back_func,
                           const JoinRequestedFunc&       in_on_join_func);

        UI::Screens::IScreen& get_screen           ()                        override;
        void                  on_back_requested    ()                        override;
        void                  on_character_typed   (const char in_character) override;
        void                  on_delete_requested  ()                        override;
        void                  on_enter             ()                        override;
        void                  on_join_requested    ()                        override;
        void                  on_shift_tapped      ()                        override;
        void                  on_symbol_page_tapped()                        override;
        void                  on_symbols_tapped    ()                        override;
        void                  on_visibility_toggled()                        override;
        // Names the network of the next opening; what was typed is kept for the same network.
        void open(const Wifi::WifiNetwork& in_network);
        // The same, with the password already typed.
        void open_with_password(const Wifi::WifiCredentials& in_credentials);
        void tick              (const uint32_t               in_now_ms) override;

    private:
        bool        is_joinable    () const;
        std::string make_shown_text() const;
        void        show_keyboard  ();
        void        show_password  ();

        bool                          m_is_password_visible = false;
        bool                          m_is_revealing        = false;
        UI::Widgets::KeyboardState    m_keyboard_state;
        Wifi::WifiNetwork             m_network;
        uint32_t                      m_now_ms              = 0;
        const UI::Widgets::ActionFunc m_on_back_func;
        const JoinRequestedFunc       m_on_join_func;
        std::string                   m_password;
        uint32_t                      m_reveal_start_ms     = 0;
        UIViews::PasswordView         m_view;
    };
}

#pragma once

#include <string>

#include "../../ui/screens/screen_base.h"
#include "../../ui/widgets/button.h"
#include "../../ui/widgets/keyboard.h"
#include "i_password_view_listener.h"

namespace PCStats::Device::Wifi::UIViews
{
    // Draws the password window and reports what the user asks for.
    class PasswordView : public UI::Screens::ScreenBase
    {
    public:
        explicit PasswordView(IPasswordViewListener& in_listener);

        void show_join_enabled(const bool                       in_is_enabled);
        void show_keyboard    (const UI::Widgets::KeyboardLayer in_layer);
        void show_network_name(const std::string&               in_name);
        // The text is shown as given: any masking has been applied.
        void show_password  (const std::string& in_shown_text);
        void show_visibility(const bool         in_is_password_visible);
        void tick           (const uint32_t     in_now_ms);

    protected:
        void draw_content(UI::Core::IPainter& in_painter) const override;

    private:
        void draw_password   (UI::Core::IPainter&             in_painter) const;
        void draw_placeholder(UI::Core::IPainter&             in_painter) const;
        void on_key          (const UI::Widgets::KeyboardKey& in_key);

        static UI::Core::Rect make_field_rect     ();
        static UI::Core::Rect make_field_text_rect();

        UI::Widgets::Button    m_back_button;
        UI::Widgets::Button    m_join_button;
        UI::Widgets::Keyboard  m_keyboard;
        IPasswordViewListener& m_listener;
        std::string            m_network_name;
        std::string            m_shown_password;
        UI::Widgets::Button    m_visibility_button;
    };
}

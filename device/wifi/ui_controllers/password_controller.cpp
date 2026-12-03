#include "password_controller.h"

PCStats::Device::Wifi::UIControllers::PasswordController::PasswordController(const UI::Widgets::ActionFunc& in_on_back_func,
                                                                             const JoinRequestedFunc&       in_on_join_func)
    :m_on_back_func(in_on_back_func),
     m_on_join_func(in_on_join_func),
     m_view        (*this)
{
    show_password();
}

PCStats::Device::UI::Screens::IScreen& PCStats::Device::Wifi::UIControllers::PasswordController::get_screen()
{
    return m_view;
}

bool PCStats::Device::Wifi::UIControllers::PasswordController::is_joinable() const
{
    // The shortest WPA passphrase.
    constexpr size_t N_MIN_PASSWORD_CHARACTERS = 8;

    return (m_password.size() >= N_MIN_PASSWORD_CHARACTERS);
}

std::string PCStats::Device::Wifi::UIControllers::PasswordController::make_shown_text() const
{
    constexpr const char* BULLET_PTR = "•";

    std::string result;

    if (m_is_password_visible)
    {
        result = m_password;
    }
    else
    {
        for (size_t n_character = 0; n_character < m_password.size(); n_character++)
        {
            const bool is_revealed = m_is_revealing                      &&
                                     n_character == m_password.size() - 1;

            if (is_revealed)
            {
                result += m_password[n_character];
            }
            else
            {
                result += BULLET_PTR;
            }
        }
    }

    return result;
}

void PCStats::Device::Wifi::UIControllers::PasswordController::on_back_requested()
{
    m_on_back_func();
}

void PCStats::Device::Wifi::UIControllers::PasswordController::on_character_typed(const char in_character)
{
    // The longest WPA passphrase.
    constexpr size_t N_MAX_PASSWORD_CHARACTERS = 63;

    if (m_password.size() < N_MAX_PASSWORD_CHARACTERS)
    {
        m_password        += in_character;
        m_is_revealing     = true;
        m_reveal_start_ms  = m_now_ms;

        m_keyboard_state.on_character_typed(in_character);

        show_keyboard();
        show_password();
    }
}

void PCStats::Device::Wifi::UIControllers::PasswordController::on_delete_requested()
{
    if (m_password.empty() == false)
    {
        m_password.pop_back();

        m_is_revealing = false;

        show_password();
    }
}

void PCStats::Device::Wifi::UIControllers::PasswordController::on_enter()
{
    m_is_password_visible = false;
    m_is_revealing        = false;

    m_keyboard_state.reset();

    m_view.show_network_name(m_network.name);

    show_keyboard();
    show_password();
}

void PCStats::Device::Wifi::UIControllers::PasswordController::on_join_requested()
{
    const bool can_join = is_joinable();

    if (can_join)
    {
        m_on_join_func(m_network,
                       m_password);
    }
}

void PCStats::Device::Wifi::UIControllers::PasswordController::on_shift_tapped()
{
    m_keyboard_state.on_shift_tapped(m_now_ms);

    show_keyboard();
}

void PCStats::Device::Wifi::UIControllers::PasswordController::on_symbol_page_tapped()
{
    m_keyboard_state.on_symbol_page_tapped();

    show_keyboard();
}

void PCStats::Device::Wifi::UIControllers::PasswordController::on_symbols_tapped()
{
    m_keyboard_state.on_symbols_tapped();

    show_keyboard();
}

void PCStats::Device::Wifi::UIControllers::PasswordController::on_visibility_toggled()
{
    m_is_password_visible = (m_is_password_visible == false);

    show_password();
}

void PCStats::Device::Wifi::UIControllers::PasswordController::open(const Wifi::WifiNetwork& in_network)
{
    if (in_network.name != m_network.name)
    {
        m_password.clear();
    }

    m_network = in_network;
}

void PCStats::Device::Wifi::UIControllers::PasswordController::open_with_password(const Wifi::WifiCredentials& in_credentials)
{
    m_network.is_secured = true;
    m_network.name       = in_credentials.name;
    m_password           = in_credentials.password;
}

void PCStats::Device::Wifi::UIControllers::PasswordController::show_keyboard()
{
    const UI::Widgets::KeyboardLayer layer = m_keyboard_state.get_layer();

    m_view.show_keyboard(layer);
}

void PCStats::Device::Wifi::UIControllers::PasswordController::show_password()
{
    const bool        can_join   = is_joinable();
    const std::string shown_text = make_shown_text();

    m_view.show_join_enabled(can_join);
    m_view.show_password    (shown_text);
    m_view.show_visibility  (m_is_password_visible);
}

void PCStats::Device::Wifi::UIControllers::PasswordController::tick(const uint32_t in_now_ms)
{
    constexpr uint32_t REVEAL_DURATION_MS = 1000;

    m_now_ms = in_now_ms;

    m_view.tick(in_now_ms);

    if (m_is_revealing                == true               &&
        in_now_ms - m_reveal_start_ms >= REVEAL_DURATION_MS)
    {
        m_is_revealing = false;

        show_password();
    }
}

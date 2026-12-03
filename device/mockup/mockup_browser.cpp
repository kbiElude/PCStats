#include "mockup_browser.h"

PCStats::Device::Mockup::MockupBrowser::MockupBrowser(const UI::Widgets::ActionFunc& in_on_exit_func)
    :m_connecting_mockup(in_on_exit_func),
     m_failure_mockup   (/* in_is_success */ false,
                         in_on_exit_func,
                         [this] { show(MockupScreen::CONNECTING); }),
     m_password_mockup  (in_on_exit_func,
                         [this] { show(MockupScreen::CONNECTING); }),
     m_screen_ptr_array {&m_password_mockup,
                         &m_connecting_mockup,
                         &m_success_mockup,
                         &m_failure_mockup},
     m_success_mockup   (/* in_is_success */ true,
                         in_on_exit_func,
                         [] {})
{
}

PCStats::Device::UI::Screens::IScreen& PCStats::Device::Mockup::MockupBrowser::get_screen()
{
    return get_screen(m_shown_screen);
}

PCStats::Device::UI::Screens::IScreen& PCStats::Device::Mockup::MockupBrowser::get_screen(const MockupScreen in_screen)
{
    return *m_screen_ptr_array[static_cast<uint32_t>(in_screen)];
}

PCStats::Device::Mockup::MockupScreen PCStats::Device::Mockup::MockupBrowser::get_shown_screen() const
{
    return m_shown_screen;
}

void PCStats::Device::Mockup::MockupBrowser::on_enter()
{
    m_is_timer_stale = true;
}

void PCStats::Device::Mockup::MockupBrowser::show(const MockupScreen in_screen)
{
    m_is_timer_stale = true;
    m_shown_screen   = in_screen;
}

void PCStats::Device::Mockup::MockupBrowser::tick(const uint32_t in_now_ms)
{
    constexpr uint32_t CONNECTING_DURATION_MS = 3000;

    if (m_is_timer_stale)
    {
        m_connecting_start_ms = in_now_ms;
        m_is_timer_stale      = false;
    }

    if (m_shown_screen                    == MockupScreen::CONNECTING &&
        in_now_ms - m_connecting_start_ms >= CONNECTING_DURATION_MS)
    {
        const MockupScreen result_screen = m_is_next_success ? MockupScreen::SUCCESS
                                                             : MockupScreen::FAILURE;

        // Alternate, so that both results can be reached.
        m_is_next_success = (m_is_next_success == false);

        show(result_screen);
    }
}

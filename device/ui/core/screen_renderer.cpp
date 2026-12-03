#include "screen_renderer.h"

#include <M5Unified.h>

#include "theme.h"
#include "utils.h"

namespace PCStats::Device::UI::Core
{
    // Divides the screen height evenly.
    static constexpr int32_t STRIP_HEIGHT = 40;
}

PCStats::Device::UI::Core::ScreenRenderer::ScreenRenderer(const FontSet& in_font_set)
    :m_painter(m_canvas,
               in_font_set)
{
}

void PCStats::Device::UI::Core::ScreenRenderer::capture(const UI::Screens::IScreen& in_screen,
                                                        const FrameChunkSink&       in_sink_func)
{
    const size_t n_strip_bytes = static_cast<size_t>(Theme::SCREEN_WIDTH) * STRIP_HEIGHT * sizeof(uint16_t);

    for (int32_t top_y = 0; top_y < Theme::SCREEN_HEIGHT; top_y += STRIP_HEIGHT)
    {
        const uint8_t* strip_data_ptr = nullptr;

        draw_strip(in_screen,
                   top_y);

        strip_data_ptr = static_cast<const uint8_t*>(m_canvas.getBuffer() );

        in_sink_func(strip_data_ptr,
                     n_strip_bytes);
    }
}

void PCStats::Device::UI::Core::ScreenRenderer::capture_panel(const FrameChunkSink& in_sink_func)
{
    const size_t n_strip_bytes = static_cast<size_t>(Theme::SCREEN_WIDTH) * STRIP_HEIGHT * sizeof(uint16_t);

    for (int32_t top_y = 0; top_y < Theme::SCREEN_HEIGHT; top_y += STRIP_HEIGHT)
    {
        lgfx::swap565_t* pixel_data_ptr = static_cast<lgfx::swap565_t*>(m_canvas.getBuffer() );

        M5.Display.readRect(0,
                            top_y,
                            Theme::SCREEN_WIDTH,
                            STRIP_HEIGHT,
                            pixel_data_ptr);

        in_sink_func(reinterpret_cast<const uint8_t*>(pixel_data_ptr),
                     n_strip_bytes);
    }
}

void PCStats::Device::UI::Core::ScreenRenderer::draw_strip(const UI::Screens::IScreen& in_screen,
                                                           const int32_t               in_top_y)
{
    m_painter.set_origin_y(in_top_y);

    m_canvas.fillScreen(Theme::COLOR_BACKGROUND);
    in_screen.draw     (m_painter);
}

bool PCStats::Device::UI::Core::ScreenRenderer::init()
{
    const void* buffer_ptr = nullptr;
    bool        result     = false;

    m_canvas.setColorDepth(16);

    buffer_ptr = m_canvas.createSprite(Theme::SCREEN_WIDTH,
                                       STRIP_HEIGHT);
    result     = (buffer_ptr != nullptr);

    return result;
}

void PCStats::Device::UI::Core::ScreenRenderer::push_strip(const UI::Screens::IScreen& in_screen,
                                                           const int32_t               in_top_y)
{
    draw_strip(in_screen,
               in_top_y);

    m_canvas.pushSprite(&M5.Display,
                        0,
                        in_top_y);

    // The transfer reads the canvas in the background; finish it before the next strip is drawn.
    M5.Display.waitDMA();
}

void PCStats::Device::UI::Core::ScreenRenderer::render(const UI::Screens::IScreen& in_screen)
{
    M5.Display.startWrite();

    for (int32_t top_y = 0; top_y < Theme::SCREEN_HEIGHT; top_y += STRIP_HEIGHT)
    {
        push_strip(in_screen,
                   top_y);
    }

    M5.Display.endWrite();
}

void PCStats::Device::UI::Core::ScreenRenderer::render_changes(const UI::Screens::IScreen& in_screen,
                                                               const DirtyRegionList&      in_dirty)
{
    M5.Display.startWrite();

    for (int32_t top_y = 0; top_y < Theme::SCREEN_HEIGHT; top_y += STRIP_HEIGHT)
    {
        const Rect strip_rect = Utils::make_rect(0,
                                                 top_y,
                                                 Theme::SCREEN_WIDTH,
                                                 STRIP_HEIGHT);

        if (in_dirty.overlaps(strip_rect) )
        {
            push_strip(in_screen,
                       top_y);
        }
    }

    M5.Display.endWrite();
}

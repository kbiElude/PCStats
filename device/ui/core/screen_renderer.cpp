#include "screen_renderer.h"

#include <M5Unified.h>
#include <esp_heap_caps.h>

#include "theme.h"
#include "utils.h"

namespace PCStats::Device::UI::Core
{
    static constexpr int32_t COLOR_DEPTH_BITS = 16;
    // Divides the screen height evenly.
    static constexpr int32_t STRIP_HEIGHT     = 40;
}

PCStats::Device::UI::Core::ScreenRenderer::ScreenRenderer(const FontSet& in_font_set)
    :m_painter(m_canvas,
               in_font_set)
{
}

PCStats::Device::UI::Core::ScreenRenderer::~ScreenRenderer()
{
    for (uint16_t* buffer_ptr : m_buffer_ptr_array)
    {
        ::heap_caps_free(buffer_ptr);
    }
}

void PCStats::Device::UI::Core::ScreenRenderer::capture(const UI::Screens::IScreen& in_screen,
                                                        const FrameChunkSink&       in_sink_func)
{
    const size_t n_strip_bytes = static_cast<size_t>(Theme::SCREEN_WIDTH) * STRIP_HEIGHT * sizeof(uint16_t);

    for (int32_t top_y = 0; top_y < Theme::SCREEN_HEIGHT; top_y += STRIP_HEIGHT)
    {
        const Rect strip_rect = make_strip_rect(top_y);

        draw_area(in_screen,
                  strip_rect);

        in_sink_func(reinterpret_cast<const uint8_t*>(m_buffer_ptr_array[m_n_buffer]),
                     n_strip_bytes);
    }
}

void PCStats::Device::UI::Core::ScreenRenderer::capture_panel(const FrameChunkSink& in_sink_func)
{
    const size_t n_strip_bytes = static_cast<size_t>(Theme::SCREEN_WIDTH) * STRIP_HEIGHT * sizeof(uint16_t);

    for (int32_t top_y = 0; top_y < Theme::SCREEN_HEIGHT; top_y += STRIP_HEIGHT)
    {
        lgfx::swap565_t* pixel_data_ptr = reinterpret_cast<lgfx::swap565_t*>(m_buffer_ptr_array[m_n_buffer]);

        M5.Display.readRect(0,
                            top_y,
                            Theme::SCREEN_WIDTH,
                            STRIP_HEIGHT,
                            pixel_data_ptr);

        in_sink_func(reinterpret_cast<const uint8_t*>(pixel_data_ptr),
                     n_strip_bytes);
    }
}

void PCStats::Device::UI::Core::ScreenRenderer::draw_area(const UI::Screens::IScreen& in_screen,
                                                          const Rect&                 in_area)
{
    const Point origin = Utils::make_point(in_area.x,
                                           in_area.y);

    m_canvas.setBuffer  (m_buffer_ptr_array[m_n_buffer],
                         in_area.width,
                         in_area.height,
                         COLOR_DEPTH_BITS);
    m_painter.set_origin(origin);

    m_canvas.fillScreen(Theme::COLOR_BACKGROUND);
    in_screen.draw     (m_painter);
}

bool PCStats::Device::UI::Core::ScreenRenderer::init()
{
    const size_t n_strip_bytes = static_cast<size_t>(Theme::SCREEN_WIDTH) * STRIP_HEIGHT * sizeof(uint16_t);

    bool result = true;

    for (uint16_t*& buffer_ptr : m_buffer_ptr_array)
    {
        // Internal memory the display's transfers can read from.
        buffer_ptr = static_cast<uint16_t*>(::heap_caps_malloc(n_strip_bytes,
                                                               MALLOC_CAP_DMA) );

        if (buffer_ptr == nullptr)
        {
            result = false;
        }
    }

    return result;
}

PCStats::Device::UI::Core::Rect PCStats::Device::UI::Core::ScreenRenderer::make_strip_rect(const int32_t in_top_y)
{
    return Utils::make_rect(0,
                            in_top_y,
                            Theme::SCREEN_WIDTH,
                            STRIP_HEIGHT);
}

void PCStats::Device::UI::Core::ScreenRenderer::push_area(const UI::Screens::IScreen& in_screen,
                                                          const Rect&                 in_area)
{
    draw_area(in_screen,
              in_area);

    // The previous piece, in the other buffer, may still be on its way.
    M5.Display.waitDMA     ();
    M5.Display.pushImageDMA(in_area.x,
                            in_area.y,
                            in_area.width,
                            in_area.height,
                            reinterpret_cast<const lgfx::swap565_t*>(m_buffer_ptr_array[m_n_buffer]) );

    m_n_buffer = (m_n_buffer + 1) % N_BUFFERS;
}

void PCStats::Device::UI::Core::ScreenRenderer::render(const UI::Screens::IScreen& in_screen)
{
    M5.Display.startWrite();

    for (int32_t top_y = 0; top_y < Theme::SCREEN_HEIGHT; top_y += STRIP_HEIGHT)
    {
        const Rect strip_rect = make_strip_rect(top_y);

        push_area(in_screen,
                  strip_rect);
    }

    M5.Display.waitDMA ();
    M5.Display.endWrite();
}

void PCStats::Device::UI::Core::ScreenRenderer::render_changes(const UI::Screens::IScreen& in_screen,
                                                               const DirtyRegionList&      in_dirty)
{
    M5.Display.startWrite();

    for (int32_t top_y = 0; top_y < Theme::SCREEN_HEIGHT; top_y += STRIP_HEIGHT)
    {
        const Rect strip_rect = make_strip_rect(top_y);
        Rect       dirty_rect;

        const bool is_dirty = in_dirty.find_bounds_within(strip_rect,
                                                          &dirty_rect);

        if (is_dirty)
        {
            push_area(in_screen,
                      dirty_rect);
        }
    }

    M5.Display.waitDMA ();
    M5.Display.endWrite();
}

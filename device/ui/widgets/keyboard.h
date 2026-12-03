#pragma once

#include <memory>
#include <vector>

#include "button.h"
#include "types.h"
#include "widget_base.h"

namespace PCStats::Device::UI::Widgets
{
    // The keys of all layers, one layer shown at a time. The key typed is the one under the finger when it
    // lifts; a held Delete repeats.
    class Keyboard : public WidgetBase
    {
    public:
        explicit Keyboard(const KeyboardKeyFunc& in_on_key_func);

        void           draw           (UI::Core::IPainter&         in_painter) const override;
        void           draw_overlay   (UI::Core::IPainter&         in_painter) const override;
        UI::Core::Rect get_redraw_rect()                                       const override;
        bool           on_touch       (const UI::Core::TouchEvent& in_event)         override;
        void           release        ()                                             override;
        // True if another layer is shown as a result.
        bool set_layer(const KeyboardLayer in_layer);
        // Drives the repeating Delete.
        void tick(const uint32_t in_now_ms);

        static UI::Core::Rect make_bounds();
        // The end of the bottom row, left free for a key of the window's own.
        static UI::Core::Rect make_corner_key_rect();

    protected:
        void on_activated() override;

    private:
        typedef std::vector<std::unique_ptr<Button>> ButtonPtrVec;

        static constexpr uint32_t N_LAYERS = 5;

        void    add_character_keys(const KeyboardLayer         in_layer,
                                   const char*                 in_characters_ptr,
                                   const int32_t               in_x,
                                   const int32_t               in_row);
        Button* add_key           (const KeyboardLayer         in_layer,
                                   const KeyboardKey&          in_key,
                                   const char*                 in_label_ptr,
                                   const UI::Core::Rect&       in_rect,
                                   const ButtonStyle&          in_style);
        void    add_layer         (const KeyboardLayer         in_layer);
        Button* find_key_ptr      (const UI::Core::Point&      in_point) const;
        bool    move_to_key       (const UI::Core::TouchEvent& in_event);
        bool    release_key       (const UI::Core::TouchEvent& in_event);

        static UI::Core::Rect make_key_rect(const int32_t in_x,
                                            const int32_t in_row,
                                            const int32_t in_width);

        Button*               m_delete_key_ptr_array[N_LAYERS] = {};
        bool                  m_has_repeated                   = false;
        bool                  m_is_repeat_timed                = false;
        ButtonPtrVec          m_key_ptr_vec_array[N_LAYERS];
        KeyboardLayer         m_layer                          = KeyboardLayer::LOWERCASE;
        uint32_t              m_next_repeat_ms                 = 0;
        const KeyboardKeyFunc m_on_key_func;
        Button*               m_pressed_key_ptr                = nullptr;
        UI::Core::Rect        m_redraw_rect;
    };
}

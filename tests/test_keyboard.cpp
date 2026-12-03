#include <gtest/gtest.h>

#include <string>

#include "ui/core/utils.h"
#include "ui/widgets/keyboard.h"
#include "ui/widgets/keyboard_state.h"

namespace Core    = PCStats::Device::UI::Core;
namespace Widgets = PCStats::Device::UI::Widgets;

namespace
{
    // Records what the keyboard reports: characters as typed, Delete as '<', Shift as '^'.
    struct KeyboardFixture
    {
        KeyboardFixture()
            :keyboard([this](const Widgets::KeyboardKey& in_key) { record(in_key); })
        {
        }

        void record(const Widgets::KeyboardKey& in_key)
        {
            switch (in_key.type)
            {
                case Widgets::KeyboardKeyType::CHARACTER: typed += in_key.character; break;
                case Widgets::KeyboardKeyType::DELETE:    typed += '<';              break;
                case Widgets::KeyboardKeyType::SHIFT:     typed += '^';              break;
                default:                                  typed += '?';              break;
            }
        }

        void touch(const Core::TouchPhase in_phase,
                   const int32_t          in_x,
                   const int32_t          in_y)
        {
            Core::TouchEvent event;

            event.phase    = in_phase;
            event.position = Core::Utils::make_point(in_x, in_y);

            keyboard.on_touch(event);
        }

        Widgets::Keyboard keyboard;
        std::string       typed;
    };
}

TEST(Keyboard, TypesTheKeyUnderTheFingerWhenItLifts)
{
    KeyboardFixture fixture;

    fixture.touch(Core::TouchPhase::PRESS,   16, 71);
    fixture.touch(Core::TouchPhase::MOVE,    48, 71);

    EXPECT_EQ(fixture.typed, "");

    fixture.touch(Core::TouchPhase::RELEASE, 48, 71);

    EXPECT_EQ(fixture.typed, "w");
}

TEST(Keyboard, LiftingOutsideTheKeysTypesNothing)
{
    KeyboardFixture fixture;

    fixture.touch(Core::TouchPhase::PRESS,   16, 71);
    fixture.touch(Core::TouchPhase::MOVE,    16, 20);
    fixture.touch(Core::TouchPhase::RELEASE, 16, 20);

    EXPECT_EQ(fixture.typed, "");
}

TEST(Keyboard, HeldDeleteRepeatsAndAddsNothingOnRelease)
{
    KeyboardFixture fixture;

    fixture.touch        (Core::TouchPhase::PRESS, 296, 167);
    fixture.keyboard.tick(1000);
    fixture.keyboard.tick(1499);

    EXPECT_EQ(fixture.typed, "");

    fixture.keyboard.tick(1500);
    fixture.keyboard.tick(1600);
    fixture.touch        (Core::TouchPhase::RELEASE, 296, 167);

    EXPECT_EQ(fixture.typed, "<<");
}

TEST(Keyboard, TappedDeleteDeletesOnce)
{
    KeyboardFixture fixture;

    fixture.touch        (Core::TouchPhase::PRESS, 296, 167);
    fixture.keyboard.tick(1000);
    fixture.touch        (Core::TouchPhase::RELEASE, 296, 167);

    EXPECT_EQ(fixture.typed, "<");
}

TEST(KeyboardState, ShiftLastsForOneLetter)
{
    Widgets::KeyboardState state;

    state.on_shift_tapped   (1000);
    state.on_character_typed(' ');

    EXPECT_EQ(state.get_layer(), Widgets::KeyboardLayer::UPPERCASE);

    state.on_character_typed('A');

    EXPECT_EQ(state.get_layer(), Widgets::KeyboardLayer::LOWERCASE);
}

TEST(KeyboardState, DoubleTapLocksCapitalsUntilShiftIsTappedAgain)
{
    Widgets::KeyboardState state;

    state.on_shift_tapped   (1000);
    state.on_shift_tapped   (1200);
    state.on_character_typed('A');

    EXPECT_EQ(state.get_layer(), Widgets::KeyboardLayer::UPPERCASE_LOCKED);

    state.on_shift_tapped(5000);

    EXPECT_EQ(state.get_layer(), Widgets::KeyboardLayer::LOWERCASE);
}

TEST(KeyboardState, SlowSecondTapReleasesShift)
{
    Widgets::KeyboardState state;

    state.on_shift_tapped(1000);
    state.on_shift_tapped(2000);

    EXPECT_EQ(state.get_layer(), Widgets::KeyboardLayer::LOWERCASE);
}

TEST(KeyboardState, SymbolPagesAndBack)
{
    Widgets::KeyboardState state;

    state.on_symbols_tapped    ();
    state.on_symbol_page_tapped();

    EXPECT_EQ(state.get_layer(), Widgets::KeyboardLayer::SYMBOLS_EXTRA);

    state.on_symbols_tapped();

    EXPECT_EQ(state.get_layer(), Widgets::KeyboardLayer::LOWERCASE);
}

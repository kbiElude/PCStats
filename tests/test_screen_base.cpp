#include <gtest/gtest.h>

#include "ui/core/utils.h"
#include "ui/screens/screen_base.h"
#include "ui/widgets/button.h"

namespace Core    = PCStats::Device::UI::Core;
namespace Screens = PCStats::Device::UI::Screens;
namespace Widgets = PCStats::Device::UI::Widgets;

namespace
{
    // Two adjacent buttons, each counting its activations.
    class TwoButtonScreen : public Screens::ScreenBase
    {
    public:
        TwoButtonScreen()
            :left (Core::Utils::make_rect(0,   0, 100, 40), 0, "Left",  Widgets::ButtonStyle(), [this] { n_left++;  }),
             right(Core::Utils::make_rect(100, 0, 100, 40), 0, "Right", Widgets::ButtonStyle(), [this] { n_right++; })
        {
            add_widget(&left);
            add_widget(&right);
        }

        bool touch(const Core::TouchPhase in_phase,
                   const int32_t          in_x,
                   const int32_t          in_y)
        {
            Core::DirtyRegionList dirty;
            Core::TouchEvent      event;

            event.phase    = in_phase;
            event.position = Core::Utils::make_point(in_x, in_y);

            on_touch(event, &dirty);

            return (dirty.is_empty() == false);
        }

        Widgets::Button left;
        Widgets::Button right;
        int             n_left  = 0;
        int             n_right = 0;

    protected:
        void draw_content(Core::IPainter&) const override
        {
        }
    };
}

TEST(ScreenBase, HighlightsOnPressAndActsOnlyOnRelease)
{
    TwoButtonScreen screen;

    EXPECT_TRUE(screen.touch(Core::TouchPhase::PRESS, 50, 20) );
    EXPECT_TRUE(screen.left.is_pressed() );
    EXPECT_EQ  (screen.n_left, 0);

    EXPECT_TRUE (screen.touch(Core::TouchPhase::RELEASE, 50, 20) );
    EXPECT_FALSE(screen.left.is_pressed() );
    EXPECT_EQ   (screen.n_left, 1);
}

TEST(ScreenBase, SlidingOffCancelsAndNeverReachesTheNeighbour)
{
    TwoButtonScreen screen;

    screen.touch(Core::TouchPhase::PRESS, 50,  20);
    screen.touch(Core::TouchPhase::MOVE,  150, 20);

    EXPECT_FALSE(screen.left.is_pressed() );
    EXPECT_FALSE(screen.right.is_pressed() );

    screen.touch(Core::TouchPhase::RELEASE, 150, 20);

    EXPECT_EQ(screen.n_left,  0);
    EXPECT_EQ(screen.n_right, 0);
}

TEST(ScreenBase, SlidingBackRestoresThePress)
{
    TwoButtonScreen screen;

    screen.touch(Core::TouchPhase::PRESS, 50, 20);
    screen.touch(Core::TouchPhase::MOVE,  50, 90);
    screen.touch(Core::TouchPhase::MOVE,  60, 20);

    EXPECT_TRUE(screen.left.is_pressed() );

    screen.touch(Core::TouchPhase::RELEASE, 60, 20);

    EXPECT_EQ(screen.n_left, 1);
}

TEST(ScreenBase, TouchStartingOnEmptySpaceDoesNothing)
{
    TwoButtonScreen screen;

    EXPECT_FALSE(screen.touch(Core::TouchPhase::PRESS,   50, 90) );
    EXPECT_FALSE(screen.touch(Core::TouchPhase::MOVE,    50, 20) );
    EXPECT_FALSE(screen.touch(Core::TouchPhase::RELEASE, 50, 20) );
    EXPECT_EQ   (screen.n_left, 0);
}

#include <gtest/gtest.h>

#include <vector>

#include "ui/core/utils.h"
#include "ui/widgets/button.h"
#include "ui/widgets/scroll_list.h"

namespace Core    = PCStats::Device::UI::Core;
namespace Widgets = PCStats::Device::UI::Widgets;

namespace
{
    // A list 200 high at y 40, filled with buttons 50 high, each counting its activations.
    struct ListFixture
    {
        explicit ListFixture(const size_t in_n_items)
            :list    (Core::Utils::make_rect(0, 40, 320, 200) ),
             n_clicks(in_n_items, 0)
        {
            for (size_t n_item = 0; n_item < in_n_items; n_item++)
            {
                list.add_item(std::unique_ptr<Widgets::WidgetBase>(new Widgets::Button(Core::Utils::make_rect(0, 0, 320, 50),
                                                                                       0,
                                                                                       "Item",
                                                                                       Widgets::ButtonStyle(),
                                                                                       [this, n_item] { n_clicks[n_item]++; }) ) );
            }
        }

        bool touch(const Core::TouchPhase in_phase,
                   const int32_t          in_y)
        {
            Core::TouchEvent event;

            event.phase    = in_phase;
            event.position = Core::Utils::make_point(100, in_y);

            return list.on_touch(event);
        }

        Widgets::ScrollList list;
        std::vector<int>    n_clicks;
    };
}

TEST(ScrollList, TapActivatesTheItemUnderTheFinger)
{
    ListFixture fixture(8);

    EXPECT_TRUE(fixture.touch(Core::TouchPhase::PRESS, 100) );

    fixture.touch(Core::TouchPhase::RELEASE, 100);

    EXPECT_EQ(fixture.n_clicks[1], 1);
}

TEST(ScrollList, SmallWobbleIsStillATap)
{
    ListFixture fixture(8);

    fixture.touch(Core::TouchPhase::PRESS,   100);
    fixture.touch(Core::TouchPhase::MOVE,    106);
    fixture.touch(Core::TouchPhase::RELEASE, 106);

    EXPECT_EQ(fixture.list.get_scroll_offset(), 0);
    EXPECT_EQ(fixture.n_clicks[1],              1);
}

TEST(ScrollList, DragScrollsAndActivatesNothing)
{
    ListFixture fixture(8);

    fixture.touch(Core::TouchPhase::PRESS, 200);

    EXPECT_TRUE(fixture.touch(Core::TouchPhase::MOVE, 100) );
    EXPECT_EQ  (fixture.list.get_scroll_offset(), 92);

    fixture.touch(Core::TouchPhase::RELEASE, 100);

    for (const int n_clicks : fixture.n_clicks)
    {
        EXPECT_EQ(n_clicks, 0);
    }

    // The item now under the same spot is the one a tap reaches.
    fixture.touch(Core::TouchPhase::PRESS,   100);
    fixture.touch(Core::TouchPhase::RELEASE, 100);

    EXPECT_EQ(fixture.n_clicks[3], 1);
}

TEST(ScrollList, ScrollingStopsAtBothEnds)
{
    ListFixture fixture(8);

    fixture.touch(Core::TouchPhase::PRESS,   100);
    fixture.touch(Core::TouchPhase::MOVE,    230);
    fixture.touch(Core::TouchPhase::RELEASE, 230);

    EXPECT_EQ(fixture.list.get_scroll_offset(), 0);

    fixture.touch(Core::TouchPhase::PRESS,   230);
    fixture.touch(Core::TouchPhase::MOVE,    -500);
    fixture.touch(Core::TouchPhase::RELEASE, -500);

    EXPECT_EQ(fixture.list.get_scroll_offset(), 200);
}

TEST(ScrollList, ShortListDoesNotScroll)
{
    ListFixture fixture(3);

    fixture.touch(Core::TouchPhase::PRESS, 150);
    fixture.touch(Core::TouchPhase::MOVE,  60);

    EXPECT_EQ(fixture.list.get_scroll_offset(), 0);
}

TEST(ScrollList, HiddenPartOfAnItemIsNotTouchable)
{
    ListFixture fixture(8);

    fixture.touch(Core::TouchPhase::PRESS,   45);
    fixture.touch(Core::TouchPhase::MOVE,    38);
    fixture.touch(Core::TouchPhase::RELEASE, 38);

    EXPECT_EQ(fixture.n_clicks[0], 0);
}

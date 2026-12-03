#include <gtest/gtest.h>

#include "ui/core/touch_gesture_recognizer.h"
#include "ui/core/utils.h"

namespace Core = PCStats::Device::UI::Core;

TEST(TouchGestureRecognizer, ReportsPressMoveAndRelease)
{
    Core::TouchEvent             event;
    Core::TouchGestureRecognizer recognizer;
    const Core::Point            first  = Core::Utils::make_point(10, 20);
    const Core::Point            second = Core::Utils::make_point(30, 40);

    ASSERT_TRUE(recognizer.update(true, first, &event) );
    EXPECT_EQ  (event.phase, Core::TouchPhase::PRESS);

    EXPECT_FALSE(recognizer.update(true, first, &event) );

    ASSERT_TRUE(recognizer.update(true, second, &event) );
    EXPECT_EQ  (event.phase,      Core::TouchPhase::MOVE);
    EXPECT_EQ  (event.position.x, 30);

    // The position sampled without a touch is meaningless; the last touched one is reported.
    ASSERT_TRUE(recognizer.update(false, Core::Point(), &event) );
    EXPECT_EQ  (event.phase,      Core::TouchPhase::RELEASE);
    EXPECT_EQ  (event.position.x, 30);
    EXPECT_EQ  (event.position.y, 40);

    EXPECT_FALSE(recognizer.update(false, Core::Point(), &event) );
}

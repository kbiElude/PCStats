#include "touch_gesture_recognizer.h"

bool PCStats::Device::UI::Core::TouchGestureRecognizer::update(const bool   in_is_touched,
                                                               const Point& in_position,
                                                               TouchEvent*  out_event_ptr)
{
    bool result = false;

    if (in_is_touched)
    {
        const bool has_moved = in_position.x != m_last_position.x ||
                               in_position.y != m_last_position.y;

        if (m_is_touched == false)
        {
            out_event_ptr->phase = TouchPhase::PRESS;
            result               = true;
        }
        else
        if (has_moved)
        {
            out_event_ptr->phase = TouchPhase::MOVE;
            result               = true;
        }

        m_last_position = in_position;
    }
    else
    if (m_is_touched)
    {
        out_event_ptr->phase = TouchPhase::RELEASE;
        result               = true;
    }

    if (result)
    {
        out_event_ptr->position = m_last_position;
    }

    m_is_touched = in_is_touched;

    return result;
}

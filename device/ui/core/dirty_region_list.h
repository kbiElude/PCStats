#pragma once

#include <vector>

#include "types.h"

namespace PCStats::Device::UI::Core
{
    // Screen areas whose appearance changed since they were last drawn.
    class DirtyRegionList
    {
    public:
        void add               (const Rect& in_rect);
        void clear             ();
        // The smallest rectangle holding all that is dirty inside the area; false if nothing is.
        bool find_bounds_within(const Rect& in_area,
                                Rect*       out_bounds_ptr) const;
        bool is_empty          ()                           const;

    private:
        std::vector<Rect> m_rect_vec;
    };
}

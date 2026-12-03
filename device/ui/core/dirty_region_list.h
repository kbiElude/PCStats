#pragma once

#include <vector>

#include "types.h"

namespace PCStats::Device::UI::Core
{
    // Screen areas whose appearance changed since they were last drawn.
    class DirtyRegionList
    {
    public:
        void add     (const Rect& in_rect);
        void clear   ();
        bool is_empty()                    const;
        bool overlaps(const Rect& in_rect) const;

    private:
        std::vector<Rect> m_rect_vec;
    };
}

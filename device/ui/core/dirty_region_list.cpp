#include "dirty_region_list.h"

#include "utils.h"

void PCStats::Device::UI::Core::DirtyRegionList::add(const Rect& in_rect)
{
    m_rect_vec.push_back(in_rect);
}

void PCStats::Device::UI::Core::DirtyRegionList::clear()
{
    m_rect_vec.clear();
}

bool PCStats::Device::UI::Core::DirtyRegionList::is_empty() const
{
    return m_rect_vec.empty();
}

bool PCStats::Device::UI::Core::DirtyRegionList::overlaps(const Rect& in_rect) const
{
    bool result = false;

    for (const Rect& dirty_rect : m_rect_vec)
    {
        if (Utils::intersects(dirty_rect, in_rect) )
        {
            result = true;

            break;
        }
    }

    return result;
}

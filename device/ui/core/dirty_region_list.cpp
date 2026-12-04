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

bool PCStats::Device::UI::Core::DirtyRegionList::find_bounds_within(const Rect& in_area,
                                                                    Rect*       out_bounds_ptr) const
{
    bool result = false;

    for (const Rect& dirty_rect : m_rect_vec)
    {
        const bool is_inside = Utils::intersects(dirty_rect,
                                                 in_area);

        if (is_inside)
        {
            const Rect part_rect = Utils::get_intersection(dirty_rect,
                                                           in_area);

            *out_bounds_ptr = result ? Utils::get_bounding_rect(*out_bounds_ptr, part_rect)
                                     : part_rect;
            result          = true;
        }
    }

    return result;
}

bool PCStats::Device::UI::Core::DirtyRegionList::is_empty() const
{
    return m_rect_vec.empty();
}

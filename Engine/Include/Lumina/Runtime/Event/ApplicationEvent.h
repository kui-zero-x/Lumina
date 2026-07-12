#pragma once

#include "Event.h"
#include <cstdint>
#include "../../Core/Types.h"

namespace Lumina
{

    class WindowCloseEvent : public Event
    {
    public:
        LM_EVENT_CLASS_TYPE(WindowClose)

        LM_EVENT_CLASS_CATEGORY(
            EventCategoryApplication
        )
    };

    class WindowResizeEvent : public Event
    {
    public:
        WindowResizeEvent(
            u32 width,
            u32 height)
            :
            m_Width(width),
            m_Height(height)
        {
        }

        u32 GetWidth() const
        {
            return m_Width;
        }

        u32 GetHeight() const
        {
            return m_Height;
        }

        LM_EVENT_CLASS_TYPE(WindowResize)

        LM_EVENT_CLASS_CATEGORY(
            EventCategoryApplication
        )

    private:
        u32 m_Width;
        u32 m_Height;
    };

}
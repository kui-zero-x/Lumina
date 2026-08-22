#pragma once

#include "Event.h"
#include <cstdint>

namespace Lumina
{

    class WindowCloseEvent : public Event
    {
    public:
        LM_EVENT_NAME(WindowClose)

        LM_EVENT_CLASS_TYPE(WindowClose)

        LM_EVENT_CLASS_CATEGORY(
            EventCategoryApplication
        )
    };

    class WindowResizeEvent : public Event
    {
    public:
        WindowResizeEvent(
            unsigned int width,
            unsigned int height)
            :
            m_Width(width),
            m_Height(height)
        {
        }

        unsigned int GetWidth() const
        {
            return m_Width;
        }

        unsigned int GetHeight() const
        {
            return m_Height;
        }

        LM_EVENT_NAME(WindowResize)

        LM_EVENT_CLASS_TYPE(WindowResize)

        LM_EVENT_CLASS_CATEGORY(
            EventCategoryApplication
        )

    private:
        unsigned int m_Width;
        unsigned int m_Height;
    };

    class WindowFramebufferResizeEvent : public Event
    {
    public:
        WindowFramebufferResizeEvent(unsigned int width, unsigned int height)
            : m_Width(width), m_Height(height)
        {
        }

        unsigned int GetWidth() const { return m_Width; }
        unsigned int GetHeight() const { return m_Height; }

        LM_EVENT_NAME(WindowFramebufferResize)
        LM_EVENT_CLASS_TYPE(WindowFramebufferResize)
        LM_EVENT_CLASS_CATEGORY(EventCategoryApplication)

    private:
        unsigned int m_Width;
        unsigned int m_Height;
    };

    class WindowFocusEvent : public Event
    {
    public:
        LM_EVENT_NAME(WindowFocus)

        LM_EVENT_CLASS_TYPE(WindowFocus)

        LM_EVENT_CLASS_CATEGORY(
            EventCategoryApplication
        )
    };

    class WindowLostFocusEvent : public Event
    {
    public:
        LM_EVENT_NAME(WindowLostFocus)

        LM_EVENT_CLASS_TYPE(WindowLostFocus)

        LM_EVENT_CLASS_CATEGORY(
            EventCategoryApplication
        )
    };

    class WindowMovedEvent : public Event
    {
    public:
        WindowMovedEvent(int x, int y)
            :
            m_X(x),
            m_Y(y)
        {
        }

        int GetX() const
        {
            return m_X;
        }

        int GetY() const
        {
            return m_Y;
        }

        LM_EVENT_NAME(WindowMoved)

        LM_EVENT_CLASS_TYPE(WindowMoved)

        LM_EVENT_CLASS_CATEGORY(
            EventCategoryApplication
        )

    private:
        int m_X;
        int m_Y;
    };

    class WindowContentScaleEvent : public Event
    {
    public:
        WindowContentScaleEvent(
            float xScale,
            float yScale)
            :
            m_XScale(xScale),
            m_YScale(yScale)
        {
        }

        float GetXScale() const { return m_XScale; }
        float GetYScale() const { return m_YScale; }

        LM_EVENT_NAME(WindowContentScale)

        LM_EVENT_CLASS_TYPE(WindowContentScale)

        LM_EVENT_CLASS_CATEGORY(
            EventCategoryApplication
        )

    private:
        float m_XScale;
        float m_YScale;
    };

}

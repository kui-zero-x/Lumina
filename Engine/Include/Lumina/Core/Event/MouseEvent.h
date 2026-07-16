#pragma once

#include "Event.h"
#include "../Input/MouseCode.h"

namespace Lumina
{
    class MouseMovedEvent : public Event
    {
    public:
        MouseMovedEvent(double x, double y)
            : m_MouseX(x), m_MouseY(y)
        {
        }

        double GetX() const
        {
            return m_MouseX;
        }

        double GetY() const
        {
            return m_MouseY;
        }

        LM_EVENT_NAME(MouseMoved)
        LM_EVENT_CLASS_TYPE(MouseMoved)
        LM_EVENT_CLASS_CATEGORY(EventCategoryMouse | EventCategoryInput)

    private:
        double m_MouseX;
        double m_MouseY;
    };

    class MouseScrolledEvent : public Event
    {
    public:
        MouseScrolledEvent(double xOffset, double yOffset)
            : m_XOffset(xOffset), m_YOffset(yOffset)
        {
        }

        double GetXOffset() const
        {
            return m_XOffset;
        }

        double GetYOffset() const
        {
            return m_YOffset;
        }

        LM_EVENT_NAME(MouseScrolled)
        LM_EVENT_CLASS_TYPE(MouseScrolled)
        LM_EVENT_CLASS_CATEGORY(EventCategoryMouse | EventCategoryInput)

    private:
        double m_XOffset;
        double m_YOffset;
    };

    class MouseButtonEvent : public Event
    {
    public:
        MouseCode GetMouseButton() const
        {
            return m_Button;
        }

        LM_EVENT_CLASS_CATEGORY(
            EventCategoryMouse |
            EventCategoryInput |
            EventCategoryMouseButton
        )

    protected:
        MouseButtonEvent(MouseCode button)
            : m_Button(button)
        {
        }

        MouseCode m_Button;
    };

    class MouseButtonPressedEvent : public MouseButtonEvent
    {
    public:
        MouseButtonPressedEvent(MouseCode button)
            : MouseButtonEvent(button)
        {
        }

        LM_EVENT_NAME(MouseButtonPressed)
        LM_EVENT_CLASS_TYPE(MouseButtonPressed)
    };

    class MouseButtonReleasedEvent : public MouseButtonEvent
    {
    public:
        MouseButtonReleasedEvent(MouseCode button)
            : MouseButtonEvent(button)
        {
        }

        LM_EVENT_NAME(MouseButtonReleased)
        LM_EVENT_CLASS_TYPE(MouseButtonReleased)
    };
}

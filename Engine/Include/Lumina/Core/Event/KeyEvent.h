#pragma once

#include "Event.h"
#include "../Input/KeyCode.h"

namespace Lumina
{

    class KeyEvent : public Event
    {
    public:
        KeyCode GetKeyCode() const
        {
            return m_KeyCode;
        }

        LM_EVENT_CLASS_CATEGORY(EventCategoryKeyboard | EventCategoryInput)

    protected:

        KeyEvent(KeyCode keycode)
            :
            m_KeyCode(keycode)
        {
        }

        KeyCode m_KeyCode;
    };

    class KeyPressedEvent : public KeyEvent
    {
    public:
        KeyPressedEvent(KeyCode keycode, int repeatCount)
            :
            KeyEvent(keycode),
            m_RepeatCount(repeatCount)
        {
        }

        int GetRepeatCount() const
        {
            return m_RepeatCount;
        }

        LM_EVENT_NAME(KeyPressed)

        LM_EVENT_CLASS_TYPE(KeyPressed)

    private:
        int m_RepeatCount;
    };

    class KeyReleasedEvent : public KeyEvent
    {
    public:
        KeyReleasedEvent(KeyCode keycode)
            :
            KeyEvent(keycode)
        {
        }

        LM_EVENT_NAME(KeyReleased)

        LM_EVENT_CLASS_TYPE(KeyReleased)
    };

    class KeyTypedEvent : public KeyEvent
    {
    public:
        KeyTypedEvent(KeyCode keycode)
            :
            KeyEvent(keycode)
        {
        }

        LM_EVENT_NAME(KeyTyped)

        LM_EVENT_CLASS_TYPE(KeyTyped)
    };

}
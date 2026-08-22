#pragma once

namespace Lumina
{
    enum class EventType
    {
        None = 0,

        // Window
        WindowClose,
        WindowResize,
        WindowFramebufferResize,
        WindowFocus,
        WindowLostFocus,
        WindowMoved,
        WindowContentScale,

        // Keyboard
        KeyPressed,
        KeyReleased,
        KeyTyped,

        // Mouse
        MouseButtonPressed,
        MouseButtonReleased,
        MouseMoved,
        MouseScrolled
    };

    enum EventCategory
    {
        None = 0,

        EventCategoryApplication = 1 << 0,

        EventCategoryInput       = 1 << 1,

        EventCategoryKeyboard    = 1 << 2,

        EventCategoryMouse       = 1 << 3,

        EventCategoryMouseButton = 1 << 4
    };

    class Event
    {
    public:
        virtual ~Event() = default;

        virtual const char* GetName() const = 0;

        virtual EventType GetEventType() const = 0;

        virtual int GetCategoryFlags() const = 0;

        bool IsInCategory(EventCategory category) { return GetCategoryFlags() & category; }

    public:

        bool Handled = false;
    };

}


#define LM_EVENT_NAME(type)                                 \
virtual const char* GetName() const override                \
{                                                           \
    return #type;                                           \
}                                       

#define LM_EVENT_CLASS_TYPE(type)                           \
static EventType GetStaticType()                            \
{                                                           \
    return EventType::type;                                 \
}                                                           \
virtual EventType GetEventType() const override             \
{                                                           \
    return GetStaticType();                                 \
} 

#define LM_EVENT_CLASS_CATEGORY(category)                   \
virtual int GetCategoryFlags() const override               \
{                                                           \
    return category;                                        \
}

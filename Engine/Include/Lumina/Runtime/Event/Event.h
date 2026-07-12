#pragma once

#include "EventType.h"
#include "EventCategory.h"

namespace Lumina
{

    class Event
    {
    public:
        virtual ~Event() = default;

        virtual EventType GetEventType() const = 0;

        virtual int GetCategoryFlags() const = 0;

        bool IsInCategory(EventCategory category)
        {
            return GetCategoryFlags() & category;
        }

    public:

        bool Handled = false;
    };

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
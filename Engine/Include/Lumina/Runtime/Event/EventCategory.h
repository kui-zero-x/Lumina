#pragma once

namespace Lumina
{

    enum EventCategory
    {
        None = 0,

        EventCategoryApplication = 1 << 0,

        EventCategoryInput = 1 << 1,

        EventCategoryKeyboard = 1 << 2,

        EventCategoryMouse = 1 << 3,

        EventCategoryMouseButton = 1 << 4
    };

}
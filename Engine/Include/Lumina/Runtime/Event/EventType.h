#pragma once

namespace Lumina
{

    enum class EventType
    {
        None = 0,

        WindowClose,
        WindowResize,

        KeyPressed,
        KeyReleased,

        MouseButtonPressed,
        MouseButtonReleased,

        MouseMoved,
        MouseScrolled
    };

}
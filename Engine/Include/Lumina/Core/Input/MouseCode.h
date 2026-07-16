#pragma once

namespace Lumina
{

    enum class MouseCode : int
    {
        Button0 = 0,
        Button1 = 1,
        Button2 = 2,
        Button3 = 3,
        Button4 = 4,
        Button5 = 5,
        Button6 = 6,
        Button7 = 7,

        // 常用鼠标按键
        Left = Button0,
        Right = Button1,
        Middle = Button2
    };

    constexpr int ToInt(MouseCode button)
    {
        return static_cast<int>(button);
    }

}
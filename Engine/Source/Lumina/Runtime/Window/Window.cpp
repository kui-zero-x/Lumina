#include "Runtime/Window/Window.h"
#include "Runtime/Window/GLFWWindow.h"

namespace Lumina
{

    std::unique_ptr<Window> Window::Create(
        const WindowSpecification& windowSpec)
    {
        return std::make_unique<GLFWWindow>(windowSpec);
    }

}
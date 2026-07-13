#include "Lumina/Platform/Window/Window.h"
#include "Lumina/Platform/Window/GLFWWindow.h"

namespace Lumina
{

    std::unique_ptr<Window> Window::Create(
        const WindowSpecification& windowSpec)
    {
        return std::make_unique<GLFWWindow>(windowSpec);
    }

}
#include "Lumina/Core/Window/Window.h"
#include "Lumina/Core/Platform.h"

#if LM_PLATFORM_WINDOWS
    #include "Lumina/Platform/Windows/GLFW/GLFWWindow.h"
#endif

namespace Lumina
{

    std::unique_ptr<Window> Window::Create(
        const WindowSpecification& windowSpec)
    {
        #if LM_PLATFORM_WINDOWS
            return std::make_unique<GLFWWindow>(windowSpec);
        #elif LM_PLATFORM_LINUX
            return std::make_unique<GLFWWindow>(windowSpec);
        #elif LM_PLATFORM_MACOS
            return std::make_unique<GLFWWindow>(windowSpec);
        #endif
    }

}
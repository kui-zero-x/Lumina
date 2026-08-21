#include "Lumina/Renderer/RendererFactory.h"
#include "Lumina/Renderer/Backend/OpenGL/OpenGLFactory.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLContext.h"
#include "Lumina/Core/Window/Window.h"
#include "Lumina/Platform/Windows/GLFW/GLFWWindow.h"

namespace Lumina
{

    std::unique_ptr<RHIContext> CreateRHIContext(GraphicsAPI api, Window* window)
    {
        switch (api)
        {
            case GraphicsAPI::OpenGL:
                return CreateOpenGLContext(static_cast<GLFWWindow*>(window));

            case GraphicsAPI::Vulkan:
                // TODO: CreateVulkanContext()
                return nullptr;

            case GraphicsAPI::D3D12:
                // TODO: CreateD3D12Context()
                return nullptr;

            case GraphicsAPI::None:

            default:
                return nullptr;
        }
    }

}
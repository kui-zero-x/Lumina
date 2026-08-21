#pragma once
#include "RHI/Core/RHIContext.h"
#include <memory>

namespace Lumina
{
    enum class GraphicsAPI
    {
        None,
        OpenGL,
        Vulkan,
        D3D12
    };

    class Window;

	std::unique_ptr<RHIContext> CreateRHIContext(GraphicsAPI api, Window* window);

}
#pragma once
#include <memory>

namespace Lumina
{

    class RHIContext;
    class RHIDevice;
    class RHISwapChain;
    class Window;

    class RendererContext
    {
    public:
        static void Init(Window* window);

        static void Shutdown();

        static RHIContext* GetRHIContext();

        static RHIDevice* GetDevice();

        static RHISwapChain* GetSwapChain();

    private:
        static std::unique_ptr<RHIContext> s_RHIContext;

        static std::shared_ptr<RHISwapChain> s_SwapChain;
    };

}
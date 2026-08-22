#include "Lumina/Renderer/RendererContext.h"
#include "Lumina/Renderer/RendererFactory.h"

#include "Lumina/Renderer/RHI/Core/RHIContext.h"
#include "Lumina/Renderer/RHI/Core/RHIDevice.h"
#include "Lumina/Renderer/RHI/RenderTarget/RHISwapChain.h"
#include "Lumina/Core/Utilities/Assert/Assert.h"
#include "Lumina/Core/Window/Window.h"

namespace Lumina
{

    std::unique_ptr<RHIContext> RendererContext::s_RHIContext;

    std::shared_ptr<RHISwapChain> RendererContext::s_SwapChain;

    void RendererContext::Init(Window* window)
    {
        s_RHIContext = CreateRHIContext(GraphicsAPI::OpenGL, window);

        LM_CORE_ASSERT(s_RHIContext, "Failed to create RHIContext!");

        LM_CORE_ASSERT(s_RHIContext->Initialize(), "Failed to initialize RHIContext!");

        SwapChainDesc desc{};
        desc.WindowHandle = window->GetNativeWindow();
        desc.Height = window->GetFramebufferHeight();
        desc.Width = window->GetFramebufferWidth();

        s_SwapChain = s_RHIContext->CreateSwapChain(desc);

        LM_CORE_ASSERT(s_SwapChain, "Failed to create SwapChain!");
    }

    void RendererContext::Shutdown()
    {
        if (!s_RHIContext)
            return;

        s_RHIContext->GetDevice()->WaitIdle();

        s_SwapChain.reset();

        s_RHIContext->Shutdown();

        s_RHIContext.reset();
    }

    RHIContext* RendererContext::GetRHIContext()
    {
        return s_RHIContext.get();
    }

    RHIDevice* RendererContext::GetDevice()
    {
        return s_RHIContext ? s_RHIContext->GetDevice() : nullptr;
    }

    RHISwapChain* RendererContext::GetSwapChain()
    {
        return s_SwapChain.get();
    }

}

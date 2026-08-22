#include "Lumina/Renderer/Renderer.h"
#include "Lumina/Renderer/RendererContext.h"
#include "Lumina/Renderer/RenderCommand.h"
#include "Lumina/Renderer/RHI/RenderTarget/RHISwapChain.h"
#include "Lumina/Renderer/RHI/Core/RHIContext.h"
#include "Lumina/Renderer/RHI/Core/RHIDevice.h"

namespace Lumina
{

    void Renderer::Init(Window* window)
    {
        RendererContext::Init(window);
        RenderCommand::Init();
    }

    void Renderer::Shutdown()
    {
        RenderCommand::Shutdown();
        RendererContext::Shutdown();
    }

    void Renderer::WaitIdle()
    {
        RHIDevice* device = RendererContext::GetDevice();

        if (device)
            device->WaitIdle();
    }

    void Renderer::BeginFrame()
    {
        RendererContext::GetRHIContext()->MakeCurrent();

        RenderCommand::Begin();
    }

    void Renderer::EndFrame()
    {
        RenderCommand::End();

        RenderCommand::Submit();

        RendererContext::GetSwapChain()->Present();
    }

    void Renderer::OnFramebufferResize(unsigned int width, unsigned int height)
    {
        if (width == 0 || height == 0)
            return;

        auto* swapChain = RendererContext::GetSwapChain();

        if (!swapChain)
            return;

        swapChain->Resize(width, height);
    }

}

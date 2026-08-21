#include "Lumina/Renderer/Renderer.h"
#include "Lumina/Renderer/RendererContext.h"
#include "Lumina/Renderer/RenderCommand.h"
#include "Lumina/Renderer/RHI/RenderTarget/RHISwapChain.h"
#include "Lumina/Renderer/RHI/Core/RHIContext.h"

namespace Lumina
{

    void Renderer::Init(Window* window)
    {
        RendererContext::Init(window);

        RenderCommand::Init();
    }

    void Renderer::Shutdown()
    {
        RendererContext::Shutdown();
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

    void Renderer::OnWindowResize(unsigned int width, unsigned int height)
    {
        if (width == 0 || height == 0)
            return;

        auto* swapChain = RendererContext::GetSwapChain();

        if (!swapChain)
            return;

        swapChain->Resize(width, height);
    }

}
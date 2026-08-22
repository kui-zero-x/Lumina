#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLRenderPass.h"
namespace Lumina
{

    OpenGLRenderPass::OpenGLRenderPass(const RenderPassDesc& desc)
        : m_Description(desc)
    {
    }

    const RenderPassDesc& OpenGLRenderPass::GetDescription() const
    {
        return m_Description;
    }

}

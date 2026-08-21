#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLSwapChain.h"
#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLFrameBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLCommon.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"

#include "Lumina/Core/Utilities/Log/Log.h"
#include "Lumina/Core/Utilities/Assert/Assert.h"

namespace Lumina
{

    OpenGLSwapChain::OpenGLSwapChain(const SwapChainDesc& desc)
        : m_Description(desc)
    {
        CreateBackBuffer();
    }

    OpenGLSwapChain::~OpenGLSwapChain()
    {
    }

    void OpenGLSwapChain::CreateBackBuffer()
    {
        m_BackBuffer = std::make_unique<OpenGLFrameBuffer>(0, m_Description.Width, m_Description.Height); // ´´½¨Ä¬ÈÏÆÁÄ»FrameBuffer
    }

    void OpenGLSwapChain::Present()
    {
        auto* window = static_cast<GLFWwindow*>(m_Description.WindowHandle);

        LM_CORE_ASSERT(window, "OpenGLSwapChain::Present(): Invalid GLFWwindow!");

        glfwSwapBuffers(window);
        LM_GL_CHECK()
    }

    void OpenGLSwapChain::Resize(unsigned int width, unsigned int height)
    {
        m_Description.Width = width;
        m_Description.Height = height;

        m_BackBuffer->Resize(width, height);
    }

    RHIFrameBuffer* OpenGLSwapChain::GetBackBuffer()
    {
        return m_BackBuffer.get();
    }

    const SwapChainDesc& OpenGLSwapChain::GetDescription() const
    {
        return m_Description;
    }

}
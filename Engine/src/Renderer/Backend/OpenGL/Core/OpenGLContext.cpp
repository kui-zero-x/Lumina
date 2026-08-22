#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLContext.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLCommon.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLDevice.h"
#include "Lumina/Renderer/Backend/OpenGL/RenderTarget/OpenGLSwapChain.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebug.h"
#include "Lumina/Core/Utilities/Log/Log.h"

namespace Lumina
{
    OpenGLContext::OpenGLContext(GLFWwindow* window)
        : m_Window(window)
    {
    }

    bool OpenGLContext::Initialize()
    {
        MakeCurrent();

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
            return false;

        if (!GLAD_GL_VERSION_4_5)
        {
            LM_CORE_ERROR("Lumina OpenGL Backend requires OpenGL 4.5 Core Profile.");
            return false;
        }

        OpenGLDebug::Initialize(); // Initialize OpenGLDebug Layer

        // ´´½¨ Device
        m_Device = std::make_unique<OpenGLDevice>();

        return true;
    }

    void OpenGLContext::Shutdown()
    {
        if (!m_Device)
            return;

        MakeCurrent();

        m_Device.reset();

        OpenGLDebug::Shutdown();   // Shutdown OpenGLDebug Layer
    }

    void OpenGLContext::MakeCurrent()
    {
        glfwMakeContextCurrent(m_Window);
    }

    void OpenGLContext::SwapBuffers()
    {
        glfwSwapBuffers(m_Window);
    }

    RHIDevice* OpenGLContext::GetDevice() const
    {
        return m_Device.get();
    }

    std::shared_ptr<RHISwapChain> OpenGLContext::CreateSwapChain(const SwapChainDesc& desc)
    {
        return std::make_shared<OpenGLSwapChain>(desc);
    }

}

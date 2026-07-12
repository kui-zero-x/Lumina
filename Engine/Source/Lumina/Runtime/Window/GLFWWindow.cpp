#include "Core/Utilities/Assert/Assert.h"
#include "Core/Types.h"
#include "Runtime/Window/GLFWWindow.h"
#include "Runtime/Event/ApplicationEvent.h"

namespace Lumina
{
    bool GLFWWindow::s_GLFWInitialized = false;

    GLFWWindow::GLFWWindow(const WindowSpecification& windowSpec)
    {
        Init(windowSpec);
    }

    GLFWWindow::~GLFWWindow()
    {
        Shutdown();
    }

    void GLFWWindow::Init(const WindowSpecification& windowSpec)
    {
        m_WindowSpec = windowSpec;

        if (!s_GLFWInitialized)
        {
            LM_CORE_ASSERT(glfwInit(), "Failed to initialize GLFW.");
            s_GLFWInitialized = true;
        }

        m_Window = glfwCreateWindow(
            static_cast<int>(m_WindowSpec.Width),
            static_cast<int>(m_WindowSpec.Height),
            m_WindowSpec.Title.c_str(),
            nullptr,
            nullptr);

        glfwSetWindowUserPointer(
            m_Window,
            this);

        glfwSetWindowCloseCallback(
            m_Window,
            [](GLFWwindow* window)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                WindowCloseEvent event;

                instance->m_EventCallback(event);
            });

        glfwSetWindowSizeCallback(
            m_Window,
            [](GLFWwindow* window,
                int width,
                int height)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                instance->m_WindowSpec.Width = width;

                instance->m_WindowSpec.Height = height;

                WindowResizeEvent event(
                    width,
                    height);

                instance->m_EventCallback(event);
            });

        LM_CORE_ASSERT(m_Window != nullptr, "Failed to create GLFW window.");

        glfwMakeContextCurrent(m_Window);

        glfwSwapInterval(m_WindowSpec.VSync ? 1 : 0);
    }

    void GLFWWindow::Shutdown()
    {
        if (m_Window)
        {
            glfwDestroyWindow(m_Window);
            m_Window = nullptr;
        }
    }

    void GLFWWindow::OnUpdate()
    {
        glfwPollEvents();
        glfwSwapBuffers(m_Window);
    }

    u32 GLFWWindow::GetWidth() const
    {
        return m_WindowSpec.Width;
    }

    u32 GLFWWindow::GetHeight() const
    {
        return m_WindowSpec.Height;
    }

    void GLFWWindow::SetVSync(bool enabled)
    {
        glfwSwapInterval(enabled ? 1 : 0);
        m_WindowSpec.VSync = enabled;
    }

    bool GLFWWindow::IsVSync() const
    {
        return m_WindowSpec.VSync;
    }

    bool GLFWWindow::ShouldClose() const
    {
        return glfwWindowShouldClose(m_Window);
    }

    void* GLFWWindow::GetNativeWindow() const
    {
        return m_Window;
    }

    void GLFWWindow::SetEventCallback(
        const EventCallbackFn& callback)
    {
        m_EventCallback = callback;
    }
}




#include "Lumina/Core/Utilities/Assert/Assert.h"
#include "Lumina/Platform/Windows/GLFW/GLFWWindow.h"
#include "Lumina/Core/Event/ApplicationEvent.h"
#include "Lumina/Core/Event/KeyEvent.h"
#include "Lumina/Core/Input/KeyCode.h"
#include "Lumina/Core/Event/MouseEvent.h"
#include "Lumina/Core/Input/MouseCode.h"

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
        WindowMode requestedMode = windowSpec.Mode;
        m_Data = WindowData(windowSpec);
        m_Data.Mode = WindowMode::Windowed;

        // Initialize GLFW
        if (!s_GLFWInitialized)
        {
            LM_CORE_ASSERT(glfwInit(), "Failed to initialize GLFW.");
            s_GLFWInitialized = true;
        }


        // GLFW Window Hints
        glfwDefaultWindowHints();
        glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


        // Create Window
        m_Window = glfwCreateWindow(
            static_cast<int>(m_Data.Width),
            static_cast<int>(m_Data.Height),
            m_Data.Title.c_str(),
            nullptr,
            nullptr
        );

        LM_CORE_ASSERT(m_Window != nullptr, "Failed to create GLFW window.");


        // Set Window User Pointer
        glfwSetWindowUserPointer(m_Window, this); 


        // Create Graphics Context
        glfwMakeContextCurrent(m_Window);
        glfwSwapInterval(m_Data.VSync ? 1 : 0);

        // DPI Scale
        {
            float xScale = 1.0f;
            float yScale = 1.0f;

            glfwGetWindowContentScale(
                m_Window,
                &xScale,
                &yScale
            );

            m_Data.DPIScale = xScale;
        }

        SetCallbacks(); // Register GLFW Callbacks
        SetWindowMode(requestedMode); // Window Mode
        glfwGetFramebufferSize(m_Window, &m_Data.FramebufferWidth, &m_Data.FramebufferHeight);
    }

    void GLFWWindow::SetCallbacks()
    {
        // Application Event
        /* 窗口关闭 */
        glfwSetWindowCloseCallback(
            m_Window,
            [](GLFWwindow* window)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                WindowCloseEvent event;

                instance->m_Data.EventCallback(event);
            });

        /* 窗口逻辑尺寸（Window Size）变化 */
        glfwSetWindowSizeCallback(
            m_Window,
            [](GLFWwindow* window,
                int width,
                int height)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                instance->m_Data.Width = width;

                instance->m_Data.Height = height;

                WindowResizeEvent event(
                    width,
                    height);

                instance->m_Data.EventCallback(event);
            });

        /* Framebuffer 像素尺寸变化 */
        glfwSetFramebufferSizeCallback(
            m_Window,
            [](GLFWwindow* window, int width, int height)
            {
                GLFWWindow* instance = static_cast<GLFWWindow*>(glfwGetWindowUserPointer(window));
                instance->m_Data.FramebufferWidth = width;
                instance->m_Data.FramebufferHeight = height;

                WindowFramebufferResizeEvent event(static_cast<unsigned int>(width), static_cast<unsigned int>(height));
                instance->m_Data.EventCallback(event);
            });

        /* 窗口移动 */
        glfwSetWindowPosCallback(
            m_Window,
            [](GLFWwindow* window, int x, int y)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                WindowMovedEvent event(x, y);

                instance->m_Data.EventCallback(event);
            });

        /* 窗口内容缩放比例（Content Scale）变化【DPI】 */
        glfwSetWindowContentScaleCallback(
            m_Window,
            [](GLFWwindow* window,
                float xScale,
                float yScale)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                instance->m_Data.DPIScale = xScale;

                WindowContentScaleEvent event(xScale, yScale);

                instance->m_Data.EventCallback(event);
            });

        /* 窗口获得焦点/失去焦点 */
        glfwSetWindowFocusCallback(
            m_Window,
            [](GLFWwindow* window,
                int focused)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                if (focused)
                {
                    WindowFocusEvent event;
                    instance->m_Data.EventCallback(event);
                }
                else
                {
                    WindowLostFocusEvent event;
                    instance->m_Data.EventCallback(event);
                }
            });


        // Layer Evnet
        /* 键盘事件 { KeyPressedEvent, KeyReleasedEvent, KeyPressedEvent(repeat) } */
        glfwSetKeyCallback(
            m_Window,
            [](GLFWwindow* window,
                int key,
                int scancode,
                int action,
                int mods)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                switch (action)
                {
                    case GLFW_PRESS:
                    {
                        KeyPressedEvent event(
                            static_cast<KeyCode>(key),
                            0);

                        instance->m_Data.EventCallback(event);

                        break;
                    }

                    case GLFW_RELEASE:
                    {
                        KeyReleasedEvent event(
                            static_cast<KeyCode>(key));

                        instance->m_Data.EventCallback(event);

                        break;
                    }

                    case GLFW_REPEAT:
                    {
                        KeyPressedEvent event(
                            static_cast<KeyCode>(key),
                            1);

                        instance->m_Data.EventCallback(event);

                        break;
                    }
                }
            });

        /* 字符输入事件（以后 ImGui、文本输入都会用到） { KeyTypedEvent } */
        glfwSetCharCallback(
            m_Window,
            [](GLFWwindow* window,
                unsigned int codepoint)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                KeyTypedEvent event(static_cast<KeyCode>(codepoint));

                instance->m_Data.EventCallback(event);
            });

        /* 鼠标移动事件 { MouseMovedEvent } */
        glfwSetCursorPosCallback(
            m_Window,
            [](GLFWwindow* window,
                double x,
                double y)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                MouseMovedEvent event(x, y);

                instance->m_Data.EventCallback(event);
            });

        /* 鼠标按钮事件 { MouseButtonPressedEvent, MouseButtonReleasedEvent } */
        glfwSetMouseButtonCallback(
            m_Window,
            [](GLFWwindow* window,
                int button,
                int action,
                int mods)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                switch (action)
                {
                    case GLFW_PRESS:
                    {
                        MouseButtonPressedEvent event(
                            static_cast<MouseCode>(button));

                        instance->m_Data.EventCallback(event);

                        break;
                    }

                    case GLFW_RELEASE:
                    {
                        MouseButtonReleasedEvent event(
                            static_cast<MouseCode>(button));

                        instance->m_Data.EventCallback(event);

                        break;
                    }
                }
            });

        /* 鼠标滚轮事件 { MouseScrolledEvent } */
        glfwSetScrollCallback(
            m_Window,
            [](GLFWwindow* window,
                double xOffset,
                double yOffset)
            {
                GLFWWindow* instance =
                    static_cast<GLFWWindow*>(
                        glfwGetWindowUserPointer(window));

                MouseScrolledEvent event(
                    xOffset,
                    yOffset);

                instance->m_Data.EventCallback(event);
            });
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
        //glfwSwapBuffers(m_Window);
    }

    int GLFWWindow::GetWidth() const
    {
        return m_Data.Width;
    }

    int GLFWWindow::GetHeight() const
    {
        return m_Data.Height;
    }

    int GLFWWindow::GetFramebufferWidth() const
    {
        return m_Data.FramebufferWidth;
    }

    int GLFWWindow::GetFramebufferHeight() const
    {
        return m_Data.FramebufferHeight;
    }

    void GLFWWindow::SetWindowMode(WindowMode mode)
    {
        if (m_Data.Mode == mode)
            return;

        if (m_Data.Mode == WindowMode::Windowed)
            SaveWindowedState();

        switch (mode)
        {
            case WindowMode::Windowed:
                SetWindowed();
                break;

            case WindowMode::Borderless:
                SetBorderless();
                break;

            case WindowMode::Fullscreen:
                SetFullscreen();
                break;
        }

        m_Data.Mode = mode;
    }

    WindowMode GLFWWindow::GetWindowMode() const
    {
        return m_Data.Mode;
    }

    float GLFWWindow::GetDPIScale() const
    {
        return m_Data.DPIScale;
    }

    void GLFWWindow::SetVSync(bool enabled)
    {
        glfwSwapInterval(enabled ? 1 : 0);
        m_Data.VSync = enabled;
    }

    bool GLFWWindow::IsVSync() const
    {
        return m_Data.VSync;
    }

    bool GLFWWindow::ShouldClose() const
    {
        return glfwWindowShouldClose(m_Window);
    }

    void* GLFWWindow::GetNativeWindow() const
    {
        return m_Window;
    }

    void GLFWWindow::SetEventCallback(const EventCallbackFn& callback)
    {
        m_Data.EventCallback = callback;
    }

    void GLFWWindow::SaveWindowedState()
    {
        glfwGetWindowPos(
            m_Window,
            &m_Data.WindowPosX,
            &m_Data.WindowPosY);

        glfwGetWindowSize(
            m_Window,
            &m_Data.WindowWidth,
            &m_Data.WindowHeight);
    }

    void GLFWWindow::SetWindowed()
    {
        glfwSetWindowAttrib(
            m_Window,
            GLFW_DECORATED,
            GLFW_TRUE);

        glfwSetWindowMonitor(
            m_Window,
            nullptr,
            m_Data.WindowPosX,
            m_Data.WindowPosY,
            m_Data.WindowWidth,
            m_Data.WindowHeight,
            0);
    }

    void GLFWWindow::SetFullscreen()
    {
        GLFWmonitor* monitor = glfwGetPrimaryMonitor();

        const GLFWvidmode* mode =
            glfwGetVideoMode(monitor);

        glfwSetWindowMonitor(
            m_Window,
            monitor,
            0,
            0,
            mode->width,
            mode->height,
            mode->refreshRate);
    }

    void GLFWWindow::SetBorderless()
    {
        GLFWmonitor* monitor = glfwGetPrimaryMonitor();

        const GLFWvidmode* mode =
            glfwGetVideoMode(monitor);

        int monitorX;
        int monitorY;

        glfwGetMonitorPos(
            monitor,
            &monitorX,
            &monitorY);

        glfwSetWindowMonitor(
            m_Window,
            nullptr,
            monitorX,
            monitorY,
            mode->width,
            mode->height,
            0);

        glfwSetWindowAttrib(
            m_Window,
            GLFW_DECORATED,
            GLFW_FALSE);
    }
}




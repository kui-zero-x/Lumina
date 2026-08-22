#pragma once

#include <GLFW/glfw3.h>
#include "../../../Core/Window/Window.h"

namespace Lumina
{
    class GLFWWindow : public Window
    {
    public:
        GLFWWindow(const WindowSpecification& windowSpec);
        virtual ~GLFWWindow();

        void OnUpdate() override;

        int GetWidth() const override;
        int GetHeight() const override;
        int GetFramebufferWidth() const override;
        int GetFramebufferHeight() const override;

        void SetWindowMode(WindowMode mode) override;
        WindowMode GetWindowMode() const override;

        float GetDPIScale() const override; // 获取当前窗口内容缩放倍率

        void SetVSync(bool enabled) override;
        bool IsVSync() const override;

        bool ShouldClose() const override;

        void* GetNativeWindow() const override;

        void SetEventCallback(const EventCallbackFn& callback) override;

    private:
        void Init(const WindowSpecification& windowSpec);
        void Shutdown();

    private:
        void SaveWindowedState();
        void SetWindowed();
        void SetFullscreen();
        void SetBorderless();

        void SetCallbacks();

    private:
        struct WindowData
        {
            std::string Title;
            int Width;
            int Height;
            int FramebufferWidth;
            int FramebufferHeight;
            bool VSync;

            float DPIScale = 1.0f;

            WindowMode Mode;

            EventCallbackFn EventCallback = [](Event&) {};

            // 切换窗口模式前，保存窗口状态：Windowed -> Borderless/Fullscreen
            int WindowPosX = 100;
            int WindowPosY = 100;
            int WindowWidth = 1600;
            int WindowHeight = 900;


            WindowData() = default;

            WindowData(const WindowSpecification& windowSpec)
                : Title(windowSpec.Title),
                  Width(windowSpec.Width),
                  Height(windowSpec.Height),
                  FramebufferWidth(windowSpec.Width),
                  FramebufferHeight(windowSpec.Height),
                  VSync(windowSpec.VSync),
                  Mode(windowSpec.Mode)
            {
            }
        };

        WindowData m_Data;

        static bool s_GLFWInitialized;

        GLFWwindow* m_Window = nullptr;
    };
}


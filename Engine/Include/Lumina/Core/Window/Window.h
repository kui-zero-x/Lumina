#pragma once

#include "../../Core/Event/Event.h"
#include "WindowMode.h"

#include <string>
#include <memory>
#include <functional>

namespace Lumina
{

    struct WindowSpecification
    {
        std::string Title = "Lumina";
        int Width = 1600;
        int Height = 900;
        bool VSync = true;
        WindowMode Mode = WindowMode::Windowed;

        WindowSpecification() = default;

        WindowSpecification(
            const std::string& title,
            int width,
            int height,
            bool vsync,
            WindowMode mode)
            : Title(title),
            Width(width),
            Height(height),
            VSync(vsync),
            Mode(mode)
        {
        }
    };

    class Window
    {
    public:
        using EventCallbackFn = std::function<void(Event&)>;

    public:
        virtual ~Window() = default;

        virtual void OnUpdate() = 0;

        virtual int GetWidth() const = 0;
        virtual int GetHeight() const = 0;
        virtual int GetFramebufferWidth() const = 0;
        virtual int GetFramebufferHeight() const = 0;

        virtual void SetWindowMode(WindowMode mode) = 0;
        virtual WindowMode GetWindowMode() const = 0;

        virtual float GetDPIScale() const = 0; // 获取当前窗口内容缩放倍率

        virtual void SetVSync(bool enabled) = 0;
        virtual bool IsVSync() const = 0 ;

        virtual bool ShouldClose() const = 0;

        virtual void* GetNativeWindow() const = 0;

        virtual void SetEventCallback(const EventCallbackFn& callback) = 0;

        static std::unique_ptr<Window> Create(const WindowSpecification& windowSpec = WindowSpecification());
    };

}

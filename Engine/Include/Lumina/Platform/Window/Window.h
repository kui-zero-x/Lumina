#pragma once

#include "../../Core/Events/Event.h"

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

        WindowSpecification() = default;

        WindowSpecification(
            const std::string& title,
            int width,
            int height,
            bool vsync)
            : Title(title),
            Width(width),
            Height(height),
            VSync(vsync)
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

        virtual void SetVSync(bool enabled) = 0;
        virtual bool IsVSync() const = 0 ;

        virtual bool ShouldClose() const = 0;

        virtual void* GetNativeWindow() const = 0;

        virtual void SetEventCallback(
            const EventCallbackFn& callback) = 0;

        static std::unique_ptr<Window> Create(
            const WindowSpecification& windowSpec = WindowSpecification());
    };

}
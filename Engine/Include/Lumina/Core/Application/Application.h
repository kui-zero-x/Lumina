#pragma once

#include "../../Core/Base.h"
#include "../../Core/Utilities/Log/Log.h"
#include "../../Core/Utilities/Time/Time.h"
#include "../../Core/Utilities/Assert/Assert.h"
#include "../../Core/Window/Window.h"
#include "../../Core/Event/ApplicationEvent.h"
#include "../../Core/Event/EventDispatcher.h"
#include "../../Core/Layer/LayerStack.h"

#include "../../Renderer/Renderer.h"
#include <memory>

namespace Lumina {

    struct ApplicationSpecification
    {
        WindowSpecification Window;
    };

    class Application
    {
    public:
        Application(const ApplicationSpecification& specification = {});
        virtual ~Application();

        virtual void Run();
        virtual void Close() { m_Running = false; };

        bool IsRunning() const { return m_Running; };

        void OnEvent(Event& event);

        void PushLayer(std::unique_ptr<Layer> layer);

        void PushOverlay(std::unique_ptr<Layer> overlay);

        static Application& Get() { return *s_Instance; };

        const ApplicationSpecification& GetSpecification() const { return m_Specification; };

        const Window& GetWindow() const { return *m_Window; };

    private:

        bool OnWindowClose(WindowCloseEvent& event);

        bool OnWindowResize(WindowResizeEvent& event);

        bool OnWindowFramebufferResize(WindowFramebufferResizeEvent& event);

        bool OnWindowMoved(WindowMovedEvent& event);

        bool OnWindowFocus(WindowFocusEvent& event);

        bool OnWindowLostFocus(WindowLostFocusEvent& event);

        bool OnWindowContentScale(WindowContentScaleEvent& event);

    private:
        static Application* s_Instance; // Application µ•¿˝

        ApplicationSpecification m_Specification; // Application ≈‰÷√

        std::unique_ptr<Window> m_Window;

        LayerStack m_LayerStack;

        bool m_Running = true;
    };

    Lumina::Application* CreateApplication();

}

#pragma once

#include "../../Core/Base.h"
#include "../../Core/Utilities/Log/Log.h"
#include "../../Core/Utilities/Time/Time.h"
#include "../../Core/Utilities/Assert/Assert.h"
#include "../Window/Window.h"
#include "../Event/ApplicationEvent.h"
#include "../Event/EventDispatcher.h"
#include "../Layer/LayerStack.h"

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

        void PushLayer(Layer* layer);

        void PushOverlay(Layer* overlay);

        static Application& Get() { return *s_Instance; };

        const ApplicationSpecification& GetSpecification() const { return m_Specification; };

    private:
        static Application* s_Instance; // Application µ•¿˝

        ApplicationSpecification m_Specification; // Application ≈‰÷√

        std::unique_ptr<Window> m_Window;

        LayerStack m_LayerStack;

        bool m_Running = true;
    };

    Lumina::Application* CreateApplication();

}
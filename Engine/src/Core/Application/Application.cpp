#include "Lumina/Core/Application/Application.h"

namespace Lumina {

	Application* Application::s_Instance = nullptr;

	Application::Application(const ApplicationSpecification& specification)
		: m_Specification(specification)
	{
		// Base System
		Log::Init();
		Time::Init();

		// Singleton Check
		LM_CORE_ASSERT(s_Instance == nullptr, "Application already exists!");
		s_Instance = this;

		// Window
		m_Window = Window::Create(specification.Window);
		m_Window->SetEventCallback(
			LM_BIND_EVENT_FN(Application::OnEvent)); // 将 Application::OnEvent 设置给 GLFWWindow -> m_EventCallback

		// success init log
		LM_CORE_INFO("Lumina Initialized");
	}

	Application::~Application() 
	{
		LM_CORE_ASSERT(s_Instance == this, "already destoryed !");

		s_Instance = nullptr;
	}

	void Application::Run()
	{
		while (m_Running)
		{
			Time::Update();

			if (m_Window->ShouldClose())
			{
				Close();
				break;
			}

			float dt = Time::GetDeltaTime();

			// Layer Update
			for (Layer* layer : m_LayerStack)
			{
				layer->OnUpdate(dt);
			}

			// Window Update
			m_Window->OnUpdate();
		}
	}

	void Application::OnEvent(Event& event)
	{
		EventDispatcher dispatcher(event);
		
		// Application 处理 Engine 级事件
		dispatcher.Dispatch<WindowCloseEvent>(
			[this](WindowCloseEvent&)
			{
				Close();
				return true;
			});

		// Layer 处理 Gameplay / Editor 事件
		for (auto it = m_LayerStack.end();
			it != m_LayerStack.begin();)
		{
			(*--it)->OnEvent(event);

			if (event.Handled)
				break;
		}
	}

	void Application::PushLayer(Layer* layer)
	{
		m_LayerStack.PushLayer(layer);
	}

	void Application::PushOverlay(Layer* overlay)
	{
		m_LayerStack.PushOverlay(overlay);
	}

}
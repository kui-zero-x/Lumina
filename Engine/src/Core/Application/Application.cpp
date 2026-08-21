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
		m_Window->SetEventCallback(LM_BIND_EVENT_FN(Application::OnEvent)); // ½« Application::OnEvent ÉèÖÃ¸ø m_Window.m_Data.EventCallback

		// Renderer Init
		Renderer::Init(m_Window.get());

		// Layer
		PushLayer(new TriangleLayer());

		// success init log
		LM_CORE_INFO("Lumina Initialized");
	}

	Application::~Application() 
	{
		LM_CORE_ASSERT(s_Instance == this, "Application already destoryed!");

		// Renderer Shutdown
		Renderer::Shutdown();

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

			Renderer::BeginFrame();

			// Layer Update
			for (Layer* layer : m_LayerStack)
			{
				layer->OnUpdate(dt);
			}

			Renderer::EndFrame();

			// Window Update
			m_Window->OnUpdate();
		}
	}

	void Application::OnEvent(Event& event)
	{
		EventDispatcher dispatcher(event);
		
		// Engine Events
		dispatcher.Dispatch<WindowCloseEvent>(
			LM_BIND_EVENT_FN(Application::OnWindowClose));

		dispatcher.Dispatch<WindowResizeEvent>(
			LM_BIND_EVENT_FN(Application::OnWindowResize));

		dispatcher.Dispatch<WindowMovedEvent>(
			LM_BIND_EVENT_FN(Application::OnWindowMoved));

		dispatcher.Dispatch<WindowFocusEvent>(
			LM_BIND_EVENT_FN(Application::OnWindowFocus));

		dispatcher.Dispatch<WindowLostFocusEvent>(
			LM_BIND_EVENT_FN(Application::OnWindowLostFocus));

		dispatcher.Dispatch<WindowContentScaleEvent>(
			LM_BIND_EVENT_FN(Application::OnWindowContentScale));

		// Dispatch to Layers (Top -> Bottom)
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

	bool Application::OnWindowClose(WindowCloseEvent& event)
	{
		Close();
		return true;
	}

	bool Application::OnWindowResize(WindowResizeEvent& event)
	{
		Renderer::OnWindowResize(event.GetWidth(), event.GetHeight());
		return false;
	}

	bool Application::OnWindowMoved(WindowMovedEvent& event)
	{
		return false;
	}

	bool Application::OnWindowFocus(WindowFocusEvent& event)
	{
		return false;
	}

	bool Application::OnWindowLostFocus(WindowLostFocusEvent& event)
	{
		return false;
	}

	bool Application::OnWindowContentScale(WindowContentScaleEvent& event)
	{
		// TODO:
		// Renderer::OnContentScaleChanged(event.GetScale());
		// ImGuiLayer::OnContentScaleChanged(...);

		return false;
	}

}
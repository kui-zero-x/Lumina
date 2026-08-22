#include "Lumina/Core/Application/Application.h"
#include "Lumina/Core/Input/Input.h"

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
		m_Window->SetEventCallback(LM_BIND_EVENT_FN(Application::OnEvent)); // 将 Application::OnEvent 设置给 m_Window.m_Data.EventCallback
		Input::Initialize(*m_Window);

		// Renderer Init
		Renderer::Init(m_Window.get());

		// success init log
		LM_CORE_INFO("Lumina Initialized");
	}

	Application::~Application() 
	{
		LM_CORE_ASSERT(s_Instance == this, "Application already destoryed!");

		Renderer::WaitIdle(); // 在销毁 Layer 前等待 GPU 空闲
		m_LayerStack.Clear(); // 安全释放 Layer 层 GPU 资源
		Renderer::Shutdown(); // 安全释放 GPU 资源
		Input::Shutdown();    // Input 在 Window 仍然存活时解除 native window 引用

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
			for (const auto& layer : m_LayerStack)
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

		dispatcher.Dispatch<WindowFramebufferResizeEvent>(
			LM_BIND_EVENT_FN(Application::OnWindowFramebufferResize));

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
			if (event.Handled)
				break;

			(*--it)->OnEvent(event);
		}
	}

	void Application::PushLayer(std::unique_ptr<Layer> layer)
	{
		m_LayerStack.PushLayer(std::move(layer));
	}

	void Application::PushOverlay(std::unique_ptr<Layer> overlay)
	{
		m_LayerStack.PushOverlay(std::move(overlay));
	}

	bool Application::OnWindowClose(WindowCloseEvent& event)
	{
		Close();
		return true;
	}

	bool Application::OnWindowResize(WindowResizeEvent& event)
	{
		return false;
	}

	bool Application::OnWindowFramebufferResize(WindowFramebufferResizeEvent& event)
	{
		Renderer::OnFramebufferResize(event.GetWidth(), event.GetHeight());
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

#include "Lumina/Core/Input/Input.h"
#include "Lumina/Core/Platform.h"
#include "Lumina/Core/Window/Window.h"

#if LM_PLATFORM_WINDOWS
	#include "Lumina/Platform/Windows/GLFW/GLFWInput.h"
#endif

namespace Lumina
{
	void Input::Initialize(Window& window)
	{
		#if LM_PLATFORM_WINDOWS
			GLFWInput::Initialize(window.GetNativeWindow());
		#endif
	}

	void Input::Shutdown()
	{
		#if LM_PLATFORM_WINDOWS
			GLFWInput::Shutdown();
		#endif
	}

	bool Input::IsKeyPressed(KeyCode key)
	{
		#if LM_PLATFORM_WINDOWS
			return GLFWInput::IsKeyPressed(key);
		#elif LM_PLATFORM_LINUX
			return LinuxInput::IsKeyPressed(key);
		#elif LM_PLATFORM_MACOS
			return MacOSInput::IsKeyPressed(key);
		#endif
	}

	bool Input::IsMouseButtonPressed(MouseCode button)
	{
		#if LM_PLATFORM_WINDOWS
			return GLFWInput::IsMouseButtonPressed(button);
		#elif LM_PLATFORM_LINUX
			return LinuxInput::IsMouseButtonPressed(button);
		#elif LM_PLATFORM_MACOS
			return MacOSInput::IsMouseButtonPressed(button);
		#endif
	}

	double Input::GetMouseX()
	{
		#if LM_PLATFORM_WINDOWS
			return GLFWInput::GetMouseX();
		#elif LM_PLATFORM_LINUX
			return LinuxInput::GetMouseX();
		#elif LM_PLATFORM_MACOS
			return MacOSInput::GetMouseX();
		#endif
	}

	double Input::GetMouseY()
	{
		#if LM_PLATFORM_WINDOWS
			return GLFWInput::GetMouseY();
		#elif LM_PLATFORM_LINUX
			return LinuxInput::GetMouseY();
		#elif LM_PLATFORM_MACOS
			return MacOSInput::GetMouseY();
		#endif
	}

	std::pair<double, double> Input::GetMousePosition()
	{
		#if LM_PLATFORM_WINDOWS
			return GLFWInput::GetMousePosition();
		#elif LM_PLATFORM_LINUX
			return LinuxInput::GetMousePosition();
		#elif LM_PLATFORM_MACOS
			return MacOSInput::GetMousePosition();
		#endif
	}

	void Input::SetCursorMode(CursorMode mode)
	{
		#if LM_PLATFORM_WINDOWS
			return GLFWInput::SetCursorMode(mode);
		#elif LM_PLATFORM_LINUX
			return LinuxInput::SetCursorMode(mode);
		#elif LM_PLATFORM_MACOS
			return MacOSInput::SetCursorMode(mode);
		#endif
	}

	CursorMode Input::GetCursorMode()
	{
		#if LM_PLATFORM_WINDOWS
			return GLFWInput::GetCursorMode();
		#elif LM_PLATFORM_LINUX
			return LinuxInput::GetCursorMode();
		#elif LM_PLATFORM_MACOS
			return MacOSInput::GetCursorMode();
		#endif
	}

}

#include "Lumina/Platform/Windows/GLFW/GLFWInput.h"
#include "Lumina/Core/Utilities/Assert/Assert.h"

#include <GLFW/glfw3.h>

namespace Lumina
{
	GLFWwindow* GLFWInput::s_Window = nullptr;
	CursorMode GLFWInput::s_CursorMode = CursorMode::Normal;

	void GLFWInput::Initialize(void* nativeWindow)
	{
		LM_CORE_ASSERT(nativeWindow, "GLFWInput requires a valid native window.");
		s_Window = static_cast<GLFWwindow*>(nativeWindow);
	}

	void GLFWInput::Shutdown()
	{
		s_Window = nullptr;
		s_CursorMode = CursorMode::Normal;
	}

	GLFWwindow* GLFWInput::GetWindow()
	{
		LM_CORE_ASSERT(s_Window, "GLFWInput is not initialized.");
		return s_Window;
	}

	bool GLFWInput::IsKeyPressed(KeyCode key)
	{
		GLFWwindow* window = GetWindow();

		auto state =
			glfwGetKey(
				window,
				ToInt(key)
			);

		return state == GLFW_PRESS;
	}

	bool GLFWInput::IsMouseButtonPressed(MouseCode button)
	{
		GLFWwindow* window = GetWindow();

		auto state =
			glfwGetMouseButton(
				window,
				ToInt(button)
			);

		return state == GLFW_PRESS;
	}

	double GLFWInput::GetMouseX()
	{
		auto [x, y] = GetMousePosition();

		return x;
	}

	double GLFWInput::GetMouseY()
	{
		auto [x, y] = GetMousePosition();

		return y;
	}

	std::pair<double, double> GLFWInput::GetMousePosition()
	{
		GLFWwindow* window = GetWindow();

		double x;
		double y;

		glfwGetCursorPos(
			window,
			&x,
			&y
		);

		return { x, y };
	}

	void GLFWInput::SetCursorMode(CursorMode mode)
	{
		GLFWwindow* window = GetWindow();

		switch (mode)
		{
			case CursorMode::Normal:

				glfwSetInputMode(
					window,
					GLFW_CURSOR,
					GLFW_CURSOR_NORMAL
				);

				break;

			case CursorMode::Hidden:

				glfwSetInputMode(
					window,
					GLFW_CURSOR,
					GLFW_CURSOR_HIDDEN
				);

				break;

			case CursorMode::Locked:

				glfwSetInputMode(
					window,
					GLFW_CURSOR,
					GLFW_CURSOR_DISABLED
				);

				break;
		}

		s_CursorMode = mode;
	}

	CursorMode GLFWInput::GetCursorMode()
	{
		return s_CursorMode;
	}

}

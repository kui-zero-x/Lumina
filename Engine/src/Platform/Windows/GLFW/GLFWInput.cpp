#include "Lumina/Platform/Windows/GLFW/GLFWInput.h"
#include "Lumina/Core/Application/Application.h"

#include <GLFW/glfw3.h>

namespace Lumina
{
	CursorMode GLFWInput::s_CursorMode = CursorMode::Normal;

	void* GLFWInput::GetNativeWindow()
	{
		return Application::Get()
			.GetWindow()
			.GetNativeWindow();
	}

	bool GLFWInput::IsKeyPressed(KeyCode key)
	{
		GLFWwindow* window =
			static_cast<GLFWwindow*>(GetNativeWindow());

		auto state =
			glfwGetKey(
				window,
				ToInt(key)
			);

		return state == GLFW_PRESS;
	}

	bool GLFWInput::IsMouseButtonPressed(MouseCode button)
	{
		GLFWwindow* window =
			static_cast<GLFWwindow*>(GetNativeWindow());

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
		GLFWwindow* window =
			static_cast<GLFWwindow*>(GetNativeWindow());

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
		GLFWwindow* window =
			static_cast<GLFWwindow*>(GetNativeWindow());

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
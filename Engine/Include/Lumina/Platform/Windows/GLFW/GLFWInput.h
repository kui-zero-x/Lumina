#pragma once

#include "Lumina/Core/Input/KeyCode.h"
#include "Lumina/Core/Input/MouseCode.h"
#include "Lumina/Core/Input/CursorMode.h"

#include <utility>

struct GLFWwindow;

namespace Lumina
{

	class GLFWInput
	{
	public:
		static void Initialize(void* nativeWindow);

		static void Shutdown();

		static bool IsKeyPressed(KeyCode key);

		static bool IsMouseButtonPressed(MouseCode button);

		static double GetMouseX();

		static double GetMouseY();

		static std::pair<double, double> GetMousePosition();

		static void SetCursorMode(CursorMode mode);

		static CursorMode GetCursorMode();

	private:
		static GLFWwindow* GetWindow();

		static GLFWwindow* s_Window;
		static CursorMode s_CursorMode;
	};

}

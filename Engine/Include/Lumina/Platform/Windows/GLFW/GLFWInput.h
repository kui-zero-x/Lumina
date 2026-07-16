#pragma once

#include "Lumina/Core/Input/KeyCode.h"
#include "Lumina/Core/Input/MouseCode.h"
#include "Lumina/Core/Input/CursorMode.h"

#include <utility>

namespace Lumina
{

	class GLFWInput
	{
	public:
		static bool IsKeyPressed(KeyCode key);

		static bool IsMouseButtonPressed(MouseCode button);

		static double GetMouseX();

		static double GetMouseY();

		static std::pair<double, double> GetMousePosition();

		static void SetCursorMode(CursorMode mode);

		static CursorMode GetCursorMode();

	private:
		static void* GetNativeWindow();

		static CursorMode s_CursorMode;
	};

}
#pragma once 

#include <utility> 

#include "Lumina/Core/Input/KeyCode.h" 
#include "Lumina/Core/Input/MouseCode.h" 
#include "Lumina/Core/Input/CursorMode.h"

namespace Lumina
{
    class Window;

	class Input
	{
	public:
		static void Initialize(Window& window);

		static void Shutdown();

		static bool IsKeyPressed(KeyCode key);

		static bool IsMouseButtonPressed(MouseCode button);

		static double GetMouseX();

		static double GetMouseY();

		static std::pair<double, double> GetMousePosition();

		static void SetCursorMode(CursorMode mode);

		static CursorMode GetCursorMode();
	};

}

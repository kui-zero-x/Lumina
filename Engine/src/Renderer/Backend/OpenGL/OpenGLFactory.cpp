#include "Lumina/Renderer/Backend/OpenGL/OpenGLFactory.h"
#include "Lumina/Platform/Windows/GLFW/GLFWWindow.h"

namespace Lumina
{

	std::unique_ptr<OpenGLContext> CreateOpenGLContext(GLFWWindow* window)
	{
		return std::make_unique<OpenGLContext>(static_cast<GLFWwindow*>(window->GetNativeWindow()));
	}

}
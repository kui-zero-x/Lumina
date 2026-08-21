#pragma once
#include "Core/OpenGLContext.h"
#include <memory>

namespace Lumina
{

	class GLFWWindow;

	std::unique_ptr<OpenGLContext> CreateOpenGLContext(GLFWWindow* window);

}
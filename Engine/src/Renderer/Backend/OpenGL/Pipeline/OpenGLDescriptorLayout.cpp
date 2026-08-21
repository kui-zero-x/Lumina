#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptorLayout.h"

namespace Lumina
{

	OpenGLDescriptorLayout::OpenGLDescriptorLayout(const DescriptorLayoutDesc& desc)
		: m_Description(desc)
	{
	}

	const DescriptorLayoutDesc& OpenGLDescriptorLayout::GetDesc() const
	{
		return m_Description;
	}

}
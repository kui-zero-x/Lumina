#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptor.h"
#include "Lumina/Renderer/Backend/OpenGL/Core/OpenGLCommon.h"
#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLBuffer.h"
#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLTexture.h"
#include "Lumina/Renderer/Backend/OpenGL/Resource/OpenGLSampler.h"
#include "Lumina/Renderer/Backend/OpenGL/Pipeline/OpenGLDescriptorLayout.h"
#include "Lumina/Renderer/Backend/OpenGL/Debug/OpenGLDebugMacros.h"
#include "Lumina/Core/Utilities/Assert/Assert.h"

namespace Lumina
{

    OpenGLDescriptor::OpenGLDescriptor(const std::shared_ptr<RHIDescriptorLayout>& layout)
        : m_Layout(layout)
    {
        DescriptorLayoutDesc desc = m_Layout->GetDesc();

        // 根据 DescriptorLayout 初始化 m_Resources 所有 kay-value：binding -> DescriptorResource
        for (auto& ele : desc.Bindings)
        {
            DescriptorResource res{ ele.Type, nullptr, nullptr, nullptr };
            m_Resources.emplace(ele.Binding, res);
        }
    }

    void OpenGLDescriptor::SetBuffer(unsigned int binding, const std::shared_ptr<RHIBuffer>& buffer)
    {
        m_Resources[binding].Buffer = buffer;
    }

    void OpenGLDescriptor::SetTexture(unsigned int binding, const std::shared_ptr<RHITexture>& texture)
    {
        LM_CORE_ASSERT(texture, "Descriptor texture is null.");

        auto resource = m_Resources.find(binding);
        LM_CORE_ASSERT(resource != m_Resources.end(),
            "Descriptor texture binding does not exist in the layout.");

        if (resource->second.Type == DescriptorType::SampledTexture ||
            resource->second.Type == DescriptorType::CombinedImageSampler)
        {
            LM_CORE_ASSERT(EnumHasFlag(texture->GetDescription().Usage,
                TextureUsageFlags::Sampled),
                "A sampled descriptor requires Sampled texture usage.");
        }

        m_Resources[binding].Texture = texture;
    }

    void OpenGLDescriptor::SetSampler(unsigned int binding, const std::shared_ptr<RHISampler>& sampler)
    {
        m_Resources[binding].Sampler = sampler;
    }

    void OpenGLDescriptor::BindResources()
    {
        for (auto& [binding, resource] : m_Resources)
        {
            switch (resource.Type)
            {
                // Uniform Buffer
                case DescriptorType::UniformBuffer:
                case DescriptorType::StorageBuffer:
                {
                    if (resource.Buffer)
                    {
                        auto buffer = std::static_pointer_cast<OpenGLBuffer>(resource.Buffer);

                        switch (resource.Type)
                        {
                            case DescriptorType::UniformBuffer:
                                LM_GL_CALL(glBindBufferBase(
                                    GL_UNIFORM_BUFFER,
                                    binding,
                                    buffer->GetHandle()
                                ));

                                break;

                            case DescriptorType::StorageBuffer:
                                LM_GL_CALL(glBindBufferBase(
                                    GL_SHADER_STORAGE_BUFFER,
                                    binding,
                                    buffer->GetHandle()
                                ));

                                break;
                        }
                    }

                    break;
                }

                // Texture
                case DescriptorType::SampledTexture:
                {
                    if (resource.Texture)
                    {
                        auto texture = std::static_pointer_cast<OpenGLTexture>(resource.Texture);

                        LM_GL_CALL(glBindTextureUnit(
                            binding,
                            texture->GetHandle()
                        ));
                    }

                    break;
                }

                // Sampler
                case DescriptorType::Sampler:
                {
                    if (resource.Sampler)
                    {
                        auto sampler = std::static_pointer_cast<OpenGLSampler>(resource.Sampler);

                        LM_GL_CALL(glBindSampler(
                            binding,
                            sampler->GetHandle()
                        ));
                    }

                    break;
                }
            }
        }
    }

}

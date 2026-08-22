#pragma once

#include "../../../RHI/Pipeline/RHIDescriptor.h"
#include "../../../RHI/Core/RHIEnums.h"

#include <unordered_map>

namespace Lumina
{
    class RHIDescriptorLayout;
    class OpenGLCommandBuffer;

    class OpenGLDescriptor final : public RHIDescriptor
    {
    public:
        OpenGLDescriptor(const std::shared_ptr<RHIDescriptorLayout>& layout);
        ~OpenGLDescriptor() override = default;

        void SetBuffer(unsigned int binding, const std::shared_ptr<RHIBuffer>& buffer) override;


        void SetTexture(unsigned int binding, const std::shared_ptr<RHITexture>& texture) override;


        void SetSampler(unsigned int binding, const std::shared_ptr<RHISampler>& sampler) override;


        const std::shared_ptr<RHIDescriptorLayout>& GetLayout() const
        {
            return m_Layout;
        }

    private:
        friend class OpenGLCommandBuffer;

        void BindResources();

        struct DescriptorResource
        {
            DescriptorType Type = DescriptorType::None;

            std::shared_ptr<RHIBuffer> Buffer;

            std::shared_ptr<RHITexture> Texture;

            std::shared_ptr<RHISampler> Sampler;
        };

    private:
        std::shared_ptr<RHIDescriptorLayout> m_Layout;

        std::unordered_map<unsigned int, DescriptorResource> m_Resources;
    };

}

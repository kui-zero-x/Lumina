#pragma once
#include <memory>

namespace Lumina
{

    class RHIBuffer;
    class RHITexture;
    class RHISampler;

    class RHIDescriptor
    {
    public:
        virtual ~RHIDescriptor() = default;

        virtual void SetBuffer(unsigned int binding, const std::shared_ptr<RHIBuffer>& buffer) = 0;

        virtual void SetTexture(unsigned int binding, const std::shared_ptr<RHITexture>& texture) = 0;

        virtual void SetSampler(unsigned int binding, const std::shared_ptr<RHISampler>& sampler) = 0;

        virtual void Bind() = 0;
    };

}
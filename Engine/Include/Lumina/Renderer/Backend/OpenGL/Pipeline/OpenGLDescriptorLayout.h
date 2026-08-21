#pragma once
#include "../../../RHI/Pipeline/RHIDescriptorLayout.h"
#include "../../../RHI/Core/RHIDefinitions.h"

namespace Lumina
{

    class OpenGLDescriptorLayout final : public RHIDescriptorLayout
    {
    public:
        explicit OpenGLDescriptorLayout(const DescriptorLayoutDesc& desc);

        const DescriptorLayoutDesc& GetDesc() const override;

    private:
        DescriptorLayoutDesc m_Description;
    };

}

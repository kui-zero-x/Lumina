#pragma once
#include "../Resource/Resource.h"

namespace Lumina
{

    class DescriptorLayoutDesc;

    class RHIDescriptorLayout : public Resource
    {
    public:
        virtual ~RHIDescriptorLayout() = default;

        virtual const DescriptorLayoutDesc& GetDesc() const = 0;
    };

}
#pragma once

#include "Resource.h"
#include "../Core/RHIDefinitions.h"


namespace Lumina
{

    class RHISampler : public Resource
    {
    public:
        virtual ~RHISampler() = default;

        virtual const SamplerDesc& GetDescription() const = 0;
    };

}
#pragma once

#include "Resource.h"
#include "../Core/RHIDefinitions.h"


namespace Lumina
{

    class RHITexture : public Resource
    {
    public:
        virtual ~RHITexture() = default;

        virtual const TextureDesc& GetDescription() const = 0;
    };

}
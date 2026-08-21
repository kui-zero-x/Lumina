#pragma once

#include "Resource.h"
#include "../Core/RHIDefinitions.h"

namespace Lumina
{

    class RHIBuffer : public Resource
    {
    public:
        virtual ~RHIBuffer() = default;

        virtual const BufferDesc& GetDescription() const = 0;
    };

}
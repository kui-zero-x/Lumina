#pragma once

#include "../Core/RHIDefinitions.h"

namespace Lumina
{

    class RHIRenderPass
    {
    public:
        virtual ~RHIRenderPass() = default;

        virtual const RenderPassDesc& GetDescription() const = 0;
    };

}

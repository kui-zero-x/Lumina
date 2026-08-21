#pragma once

#include "../Core/RHIDefinitions.h"

namespace Lumina
{

    class RHIRenderPass
    {
    public:
        virtual ~RHIRenderPass() = default;

        virtual void Begin() = 0;

        virtual void End() = 0;

        virtual const RenderPassDesc& GetDescription() const = 0;
    };

}
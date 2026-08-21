#pragma once

#include "../Core/RHIDefinitions.h"

namespace Lumina
{

    class RHIPipelineState
    {
    public:
        virtual ~RHIPipelineState() = default;

        virtual const PipelineStateDesc& GetDescription() const = 0;
    };

}
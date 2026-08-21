#pragma once

#include "../Core/RHIDefinitions.h"

namespace Lumina
{

    class RHIShader
    {
    public:
        virtual ~RHIShader() = default;

        virtual const ShaderDesc& GetDescription() const = 0;
    };

}
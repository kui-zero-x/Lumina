#pragma once

#include "../Core/RHIDefinitions.h"

namespace Lumina
{

    class RHIShaderProgram
    {
    public:
        virtual ~RHIShaderProgram() = default;

        virtual const ShaderProgramDesc& GetDescription() const = 0;
    };

}
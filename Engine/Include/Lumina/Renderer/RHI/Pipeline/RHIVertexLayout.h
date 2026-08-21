#pragma once

#include "../Core/RHIDefinitions.h"

namespace Lumina
{

    class RHIVertexLayout
    {
    public:
        virtual ~RHIVertexLayout() = default;

        virtual const VertexLayoutDesc& GetDescription() const = 0;
    };

}
#pragma once

#include "../Core/RHIDefinitions.h"

namespace Lumina
{

    class RHISwapChain
    {
    public:
        virtual ~RHISwapChain() = default;

        virtual void Present() = 0;

        virtual void Resize(unsigned int width, unsigned int height) = 0;

        virtual RHIFrameBuffer* GetBackBuffer() = 0;

        virtual const SwapChainDesc& GetDescription() const = 0;
    };

}
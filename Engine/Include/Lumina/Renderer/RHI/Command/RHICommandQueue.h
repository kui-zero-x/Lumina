#pragma once

namespace Lumina
{

    class RHICommandBuffer;

    class RHICommandQueue
    {
    public:
        virtual ~RHICommandQueue() = default;

        virtual void Submit(RHICommandBuffer* commandBuffer) = 0;

        // virtual void WaitIdle() = 0;
    };

}
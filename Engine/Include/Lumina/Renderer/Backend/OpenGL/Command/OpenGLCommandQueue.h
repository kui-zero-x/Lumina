#pragma once

#include "../../../RHI/Command/RHICommandQueue.h"

namespace Lumina
{

    class OpenGLCommandQueue : public RHICommandQueue
    {
    public:
        OpenGLCommandQueue() = default;
        ~OpenGLCommandQueue() override = default;

        void Submit(RHICommandBuffer* commandBuffer) override;
    };

}
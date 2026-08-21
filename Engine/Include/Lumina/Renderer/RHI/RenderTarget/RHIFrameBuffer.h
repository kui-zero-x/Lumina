#pragma once

#include "../Core/RHIDefinitions.h"

namespace Lumina
{

    class RHIFrameBuffer
    {
    public:
        virtual ~RHIFrameBuffer() = default;

        virtual void Bind() = 0;

        virtual void Unbind() = 0; // ÇÐ»»°ó¶¨µ½Ä¬ÈÏFrameBuffer -> ScreenBuffer

        virtual void Resize(unsigned int width, unsigned int height) = 0;

        virtual const FrameBufferDesc& GetDescription() const = 0;
    };

}
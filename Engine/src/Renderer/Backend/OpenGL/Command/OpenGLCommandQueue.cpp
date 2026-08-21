#include "Lumina/Renderer/Backend/OpenGL/Command/OpenGLCommandQueue.h"
#include "Lumina/Renderer/Backend/OpenGL/Command/OpenGLCommandBuffer.h"

namespace Lumina
{

    void OpenGLCommandQueue::Submit(RHICommandBuffer* commandBuffer)
    {
        // OpenGL commands are issued directly.
    }

}
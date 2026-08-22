#pragma once

namespace Lumina
{

    class Window;

    class Renderer
    {
    public:
        static void Init(Window* window);

        static void WaitIdle();

        static void Shutdown();

        static void BeginFrame();

        static void EndFrame();

        // Event
        static void OnFramebufferResize(unsigned int width, unsigned int height);
    };

}

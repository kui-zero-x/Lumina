#include <GLFW/glfw3.h>
#include "Window.h"
#include "../../Core/Types.h"

namespace Lumina
{
    class GLFWWindow : public Window
    {
    public:
        GLFWWindow(const WindowSpecification& windowSpec);
        virtual ~GLFWWindow();

        void OnUpdate() override;

        u32 GetWidth() const override;
        u32 GetHeight() const override;

        void SetVSync(bool enabled) override;
        bool IsVSync() const override;

        bool ShouldClose() const override;

        void* GetNativeWindow() const override;

        void SetEventCallback(
            const EventCallbackFn& callback) override;

    private:
        void Init(const WindowSpecification& windowSpec);
        void Shutdown();

    private:
        GLFWwindow* m_Window = nullptr;

        WindowSpecification m_WindowSpec;

        EventCallbackFn m_EventCallback;

        static bool s_GLFWInitialized;
    };
}


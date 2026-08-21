#pragma once

#include "../../../RHI/Core/RHIContext.h"

struct GLFWwindow;

namespace Lumina
{

    class OpenGLDevice;

    class OpenGLContext : public RHIContext
    {
    public:
        explicit OpenGLContext(GLFWwindow* window);
        ~OpenGLContext() override = default;

        bool Initialize() override;

        void Shutdown() override;

        void MakeCurrent() override; // 绑定当前 Graphics Context

        void SwapBuffers() override; // 底层交换 Buffer(RHISwapChain::Present()已经替代此方法，此处留作备用)

        RHIDevice* GetDevice() const override;

        std::shared_ptr<RHISwapChain> CreateSwapChain(const SwapChainDesc& desc) override;

    private:
        GLFWwindow* m_Window;

        std::unique_ptr<OpenGLDevice> m_Device;
    };

}
#pragma once
#include <memory>

namespace Lumina
{

    class RHIDevice;
    class RHISwapChain;

    struct SwapChainDesc;

    class RHIContext
    {
    public:

        virtual ~RHIContext() = default;

        virtual bool Initialize() = 0;

        virtual void Shutdown() = 0;

        virtual void MakeCurrent() = 0;

        virtual void SwapBuffers() = 0;

        virtual RHIDevice* GetDevice() const = 0;

        virtual std::shared_ptr<RHISwapChain> CreateSwapChain(const SwapChainDesc& desc) = 0;
    };

}
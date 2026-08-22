#pragma once

#include "Layer.h"
#include <memory>
#include <vector>

namespace Lumina
{

    class LayerStack
    {
    public:
        LayerStack() = default;
        ~LayerStack();

        void PushLayer(std::unique_ptr<Layer> layer);

        void PushOverlay(std::unique_ptr<Layer> overlay);

        std::unique_ptr<Layer> PopLayer(Layer* layer);

        std::unique_ptr<Layer> PopOverlay(Layer* overlay);

        void Clear();

        auto begin() { return m_Layers.begin(); }

        auto end() { return m_Layers.end(); }

    private:
        std::vector<std::unique_ptr<Layer>> m_Layers;

        int m_LayerInsertIndex = 0;
    };

}

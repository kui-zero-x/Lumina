#pragma once

#include "Layer.h"
#include <vector>

namespace Lumina
{

    class LayerStack
    {
    public:
        LayerStack() = default;
        ~LayerStack();

        void PushLayer(Layer* layer);

        void PushOverlay(Layer* overlay);

        void PopLayer(Layer* layer);

        void PopOverlay(Layer* overlay);

        auto begin() { return m_Layers.begin(); }

        auto end() { return m_Layers.end(); }

    private:
        std::vector<Layer*> m_Layers;

        int m_LayerInsertIndex = 0;
    };

}
#include "Lumina/Core/Layer/LayerStack.h"
#include <algorithm>

namespace Lumina
{
    LayerStack::~LayerStack()
    {
        Clear();
    }

    void LayerStack::PushLayer(std::unique_ptr<Layer> layer)
    {
        if (!layer)
            return;

        Layer* instance = layer.get();
        m_Layers.emplace(m_Layers.begin() + m_LayerInsertIndex, std::move(layer));
        ++m_LayerInsertIndex;
        instance->OnAttach();
    }

    void LayerStack::PushOverlay(std::unique_ptr<Layer> overlay)
    {
        if (!overlay)
            return;

        Layer* instance = overlay.get();
        m_Layers.emplace_back(std::move(overlay));
        instance->OnAttach();
    }

    std::unique_ptr<Layer> LayerStack::PopLayer(Layer* layer)
    {
        auto end = m_Layers.begin() + m_LayerInsertIndex;
        auto it = std::find_if(m_Layers.begin(), end,
            [layer](const std::unique_ptr<Layer>& candidate) { return candidate.get() == layer; });

        if (it == end)
            return nullptr;

        (*it)->OnDetach();
        std::unique_ptr<Layer> removed = std::move(*it);
        m_Layers.erase(it);
        --m_LayerInsertIndex;
        return removed;
    }

    std::unique_ptr<Layer> LayerStack::PopOverlay(Layer* overlay)
    {
        auto begin = m_Layers.begin() + m_LayerInsertIndex;
        auto it = std::find_if(begin, m_Layers.end(),
            [overlay](const std::unique_ptr<Layer>& candidate) { return candidate.get() == overlay; });

        if (it == m_Layers.end())
            return nullptr;

        (*it)->OnDetach();
        std::unique_ptr<Layer> removed = std::move(*it);
        m_Layers.erase(it);
        return removed;
    }

    void LayerStack::Clear()
    {
        for (auto it = m_Layers.rbegin(); it != m_Layers.rend(); ++it)
            (*it)->OnDetach();

        m_Layers.clear();
        m_LayerInsertIndex = 0;
    }
}

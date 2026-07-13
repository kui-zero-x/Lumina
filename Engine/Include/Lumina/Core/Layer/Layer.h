#pragma once

#include <string>

namespace Lumina
{

    class Event;

    class Layer
    {
    public:
        explicit Layer(const std::string& name = "Layer");
        virtual ~Layer() = default;

        virtual void OnAttach() {}
        virtual void OnDetach() {}

        virtual void OnUpdate(float deltaTime) {}

        virtual void OnEvent(Event& event) {}

        const std::string& GetName() const { return m_Name; }

    private:
        std::string m_Name;
    };

}
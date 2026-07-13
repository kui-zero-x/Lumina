#pragma once

#include "Lumina/Lumina.h"

class SandboxLayer : public Lumina::Layer
{
public:
    SandboxLayer()
        : Layer("SandboxLayer")
    {
    }

    void OnAttach() override
    {
        LM_CLIENT_INFO("SandboxLayer Attached");
    }

    void OnDetach() override
    {
        LM_CLIENT_INFO("SandboxLayer Detached");
    }

    void OnUpdate(float ts) override
    {
        // 暂时留空
    }

    void OnEvent(Lumina::Event& event) override
    {
        // Input 系统完成后再处理事件
    }
};
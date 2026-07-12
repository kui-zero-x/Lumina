#pragma once

#include "Application.h"

extern Lumina::Application* Lumina::CreateApplication();

int main()
{
    auto app = Lumina::CreateApplication();
    app->Run();
    delete app;
    return 0;
}
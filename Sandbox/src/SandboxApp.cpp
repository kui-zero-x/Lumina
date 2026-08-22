#include "SandboxLayer.h"
#include "TriangleLayer.h"
#include <memory>

class SandboxApp : public Lumina::Application
{
public:
    SandboxApp(const Lumina::ApplicationSpecification& spec)
        : Application(spec)
    { 
        Lumina::Path::Initialize(
            Lumina::FileSystem::GetWorkingDirectory().parent_path().parent_path(),
            {});

        PushLayer(std::make_unique<Lumina::TriangleLayer>());
        PushLayer(std::make_unique<SandboxLayer>());

        LM_CLIENT_INFO("Sandbox Started");
    }

    void OpenProject(const std::filesystem::path& path)
    {
        Lumina::Path::SetProjectRoot(path);
    }
};

Lumina::Application* Lumina::CreateApplication()
{
    WindowSpecification windowSpec;
    windowSpec.Title = "Sandbox";
    windowSpec.Width = 1920;
    windowSpec.Height = 1080;

    ApplicationSpecification spec;
    spec.Window = windowSpec;

    return new SandboxApp(spec);
}

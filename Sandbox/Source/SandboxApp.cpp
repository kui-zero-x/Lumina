#include "Lumina.h"
#include "SandboxLayer.h"

class SandboxApp : public Lumina::Application
{
public:
    SandboxApp(const Lumina::ApplicationSpecification& spec)
        : Application(spec)
    { 
        Lumina::Path::Initialize(
            Lumina::FileSystem::GetWorkingDirectory().parent_path().parent_path(),
            {});

        PushLayer(new SandboxLayer());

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
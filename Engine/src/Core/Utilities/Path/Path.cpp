#include "Lumina/Core/Utilities/Path/Path.h"

namespace Lumina
{

    std::filesystem::path Path::s_EngineRoot;
    std::filesystem::path Path::s_ProjectRoot;

    std::filesystem::path Path::s_EngineAssets;
    std::filesystem::path Path::s_Shaders;

    std::filesystem::path Path::s_Assets;
    std::filesystem::path Path::s_Cache;
    std::filesystem::path Path::s_Config;
    std::filesystem::path Path::s_Saved;

    void Path::Initialize(const std::filesystem::path& engineRoot,
        const std::filesystem::path& projectRoot)
    {
        s_EngineRoot = std::filesystem::absolute(engineRoot);
        s_ProjectRoot = std::filesystem::absolute(projectRoot);

        s_EngineAssets = s_EngineRoot / "Assets";
        s_Shaders = s_EngineRoot / "Shaders";

        UpdateProjectPaths();
    }

    void Path::SetProjectRoot(const std::filesystem::path& projectRoot)
    {
        s_ProjectRoot = std::filesystem::absolute(projectRoot);

        UpdateProjectPaths();
    }

    void Path::UpdateProjectPaths()
    {
        s_Assets = s_ProjectRoot / "Assets";
        s_Cache = s_ProjectRoot / "Cache";
        s_Config = s_ProjectRoot / "Config";
        s_Saved = s_ProjectRoot / "Saved";
    }

    const std::filesystem::path& Path::EngineRoot()
    {
        return s_EngineRoot;
    }

    const std::filesystem::path& Path::ProjectRoot()
    {
        return s_ProjectRoot;
    }

    const std::filesystem::path& Path::EngineAssets()
    {
        return s_EngineAssets;
    }

    const std::filesystem::path& Path::Shaders()
    {
        return s_Shaders;
    }

    const std::filesystem::path& Path::Assets()
    {
        return s_Assets;
    }

    const std::filesystem::path& Path::Cache()
    {
        return s_Cache;
    }

    const std::filesystem::path& Path::Config()
    {
        return s_Config;
    }

    const std::filesystem::path& Path::Saved()
    {
        return s_Saved;
    }

}
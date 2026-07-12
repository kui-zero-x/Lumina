#pragma once

#include <filesystem>

namespace Lumina
{
    class Path
    {
    public:

        static void Initialize(const std::filesystem::path& engineRoot,         // 把 Engine Root 和 Project Root 分离。
            const std::filesystem::path& projectRoot);

        static void SetProjectRoot(const std::filesystem::path& projectRoot);   // 设置当前项目 Project Root

        // Lumina Root & Game Project Root
        static const std::filesystem::path& EngineRoot();
        static const std::filesystem::path& ProjectRoot();

        // Lumina { Engine、SandBox、Assets ... } Path
        static const std::filesystem::path& EngineAssets();
        static const std::filesystem::path& Shaders();

        // Game Project { Assets、Cache、Config、Saved ... } Path
        static const std::filesystem::path& Assets();
        static const std::filesystem::path& Cache();
        static const std::filesystem::path& Config();
        static const std::filesystem::path& Saved();

    private:
        static void UpdateProjectPaths();   // 更新项目相关资源路径

    private:
        static std::filesystem::path s_EngineRoot;
        static std::filesystem::path s_ProjectRoot;

        static std::filesystem::path s_EngineAssets;
        static std::filesystem::path s_Shaders;

        static std::filesystem::path s_Assets;
        static std::filesystem::path s_Cache;
        static std::filesystem::path s_Config;
        static std::filesystem::path s_Saved;
    };
}
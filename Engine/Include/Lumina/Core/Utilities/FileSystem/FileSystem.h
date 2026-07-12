#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace Lumina
{
    class FileSystem
    {
    public:
        static bool Exists(const std::filesystem::path& path);

        static bool CreateDirectory(const std::filesystem::path& path); // 创建指定目录，支持递归创建

        static bool Remove(const std::filesystem::path& path); // 移除 "文件/空目录"

        static bool Copy(
            const std::filesystem::path& from,
            const std::filesystem::path& to);

        static std::string ReadText(
            const std::filesystem::path& path);

        static bool WriteText(
            const std::filesystem::path& path,
            const std::string& text);

        static std::vector<uint8_t> ReadBinary(
            const std::filesystem::path& path);

        static bool WriteBinary(
            const std::filesystem::path& path,
            const std::vector<uint8_t>& data);

        static std::filesystem::path GetWorkingDirectory();

        static bool SetWorkingDirectory(const std::filesystem::path& path);
    };
}
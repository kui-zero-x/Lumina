#pragma once

#include <memory>

#include <spdlog/spdlog.h>

namespace Lumina
{
    class Log
    {
    public:
        static void Init();

        static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }
        static std::shared_ptr<spdlog::logger>& GetClientLogger() { return s_ClientLogger; }

    private:
        static std::shared_ptr<spdlog::logger> s_CoreLogger;
        static std::shared_ptr<spdlog::logger> s_ClientLogger;
    };
}

// Core Log Macros
#define LM_CORE_TRACE(...)    ::Lumina::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define LM_CORE_DEBUG(...)    ::Lumina::Log::GetCoreLogger()->debug(__VA_ARGS__)
#define LM_CORE_INFO(...)     ::Lumina::Log::GetCoreLogger()->info(__VA_ARGS__)
#define LM_CORE_WARN(...)     ::Lumina::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define LM_CORE_ERROR(...)    ::Lumina::Log::GetCoreLogger()->error(__VA_ARGS__)
#define LM_CORE_CRITICAL(...) ::Lumina::Log::GetCoreLogger()->critical(__VA_ARGS__)

// Client Log Macros
#define LM_CLIENT_TRACE(...)         ::Lumina::Log::GetClientLogger()->trace(__VA_ARGS__)
#define LM_CLIENT_DEBUG(...)         ::Lumina::Log::GetClientLogger()->debug(__VA_ARGS__)
#define LM_CLIENT_INFO(...)          ::Lumina::Log::GetClientLogger()->info(__VA_ARGS__)
#define LM_CLIENT_WARN(...)          ::Lumina::Log::GetClientLogger()->warn(__VA_ARGS__)
#define LM_CLIENT_ERROR(...)         ::Lumina::Log::GetClientLogger()->error(__VA_ARGS__)
#define LM_CLIENT_CRITICAL(...)      ::Lumina::Log::GetClientLogger()->critical(__VA_ARGS__)
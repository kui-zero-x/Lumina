#include "Lumina/Core//Utilities/Log/Log.h"

#include <spdlog/sinks/stdout_color_sinks.h>

namespace Lumina
{
    std::shared_ptr<spdlog::logger> Log::s_CoreLogger;
    std::shared_ptr<spdlog::logger> Log::s_ClientLogger;

    void Log::Init()
    {
        //spdlog::set_pattern("[%T] [%^%l%$] %n: %v");  // Êä³ö -> [16:45:23] [info] Core: Renderer initialized
        spdlog::set_pattern("[%T] [%n] [%^%l%$] %v"); // Êä³ö -> [16:45:23] [Core] [info] Renderer initialized

        s_CoreLogger = spdlog::stdout_color_mt("Core");
        s_CoreLogger->set_level(spdlog::level::trace);

        s_ClientLogger = spdlog::stdout_color_mt("Client");
        s_ClientLogger->set_level(spdlog::level::trace);
    }
}
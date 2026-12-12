#include "../pch.hpp"

#include "csys/core/log.hpp"
#include <spdlog/sinks/stdout_color_sinks.h>

namespace csys {

std::shared_ptr<spdlog::logger> Log::s_CoreLogger;
std::shared_ptr<spdlog::logger> Log::s_ClientLogger;

void Log::Init() {
    spdlog::set_pattern("%^[%T] [%n] [%l] %v%$");

    s_CoreLogger = spdlog::stdout_color_mt("engine");
    s_CoreLogger->set_level(spdlog::level::trace);

    s_ClientLogger = spdlog::stdout_color_mt("app");
    s_ClientLogger->set_level(spdlog::level::trace);
}

} // namespace csys

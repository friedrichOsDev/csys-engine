#pragma once
// IWYU pragma: private, include <csys/csys.hpp>

#include <memory>
#include <spdlog/spdlog.h>

namespace csys {

class Log {
public:
    static void Init();

    static std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }
    static std::shared_ptr<spdlog::logger>& GetClientLogger() { return s_ClientLogger; }

private:
    static std::shared_ptr<spdlog::logger> s_CoreLogger;
    static std::shared_ptr<spdlog::logger> s_ClientLogger;
};

} // namespace csys

#define CSYS_CORE_TRACE(...) ::csys::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define CSYS_CORE_INFO(...) ::csys::Log::GetCoreLogger()->info(__VA_ARGS__)
#define CSYS_CORE_WARN(...) ::csys::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define CSYS_CORE_ERROR(...) ::csys::Log::GetCoreLogger()->error(__VA_ARGS__)
#define CSYS_CORE_CRITICAL(...) ::csys::Log::GetCoreLogger()->critical(__VA_ARGS__)

#define CSYS_TRACE(...) ::csys::Log::GetClientLogger()->trace(__VA_ARGS__)
#define CSYS_INFO(...) ::csys::Log::GetClientLogger()->info(__VA_ARGS__)
#define CSYS_WARN(...) ::csys::Log::GetClientLogger()->warn(__VA_ARGS__)
#define CSYS_ERROR(...) ::csys::Log::GetClientLogger()->error(__VA_ARGS__)
#define CSYS_CRITICAL(...) ::csys::Log::GetClientLogger()->critical(__VA_ARGS__)

#ifdef CSYS_RELEASE
    #undef CSYS_CORE_TRACE
    #undef CSYS_TRACE
    #define CSYS_CORE_TRACE(...) ((void)0)
    #define CSYS_TRACE(...) ((void)0)
#endif
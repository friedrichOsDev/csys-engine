#pragma once
// IWYU pragma: private, include <csys/csys.hpp>

#include <format>
#include <string_view>
#include <utility>

namespace csys {

enum class LogLevel : unsigned char {
    Trace,
    Info,
    Warn,
    Error,
    Critical
};

class Log {
public:
    static void Init();
    static void Shutdown();
    static bool IsInitialized();

    static void LogCore(LogLevel level, std::string_view message);
    static void LogClient(LogLevel level, std::string_view message);

    template <typename... Args>
    static void Core(LogLevel level, std::format_string<Args...> fmt, Args&&... args) {
        if (!IsInitialized()) {
            return;
        }
        LogCore(level, std::format(fmt, std::forward<Args>(args)...));
    }

    template <typename... Args>
    static void Client(LogLevel level, std::format_string<Args...> fmt, Args&&... args) {
        if (!IsInitialized()) {
            return;
        }
        LogClient(level, std::format(fmt, std::forward<Args>(args)...));
    }
};

} // namespace csys

#define CSYS_CORE_TRACE(...)    ::csys::Log::Core(::csys::LogLevel::Trace, __VA_ARGS__)
#define CSYS_CORE_INFO(...)     ::csys::Log::Core(::csys::LogLevel::Info, __VA_ARGS__)
#define CSYS_CORE_WARN(...)     ::csys::Log::Core(::csys::LogLevel::Warn, __VA_ARGS__)
#define CSYS_CORE_ERROR(...)    ::csys::Log::Core(::csys::LogLevel::Error, __VA_ARGS__)
#define CSYS_CORE_CRITICAL(...) ::csys::Log::Core(::csys::LogLevel::Critical, __VA_ARGS__)

#define CSYS_TRACE(...)         ::csys::Log::Client(::csys::LogLevel::Trace, __VA_ARGS__)
#define CSYS_INFO(...)          ::csys::Log::Client(::csys::LogLevel::Info, __VA_ARGS__)
#define CSYS_WARN(...)          ::csys::Log::Client(::csys::LogLevel::Warn, __VA_ARGS__)
#define CSYS_ERROR(...)         ::csys::Log::Client(::csys::LogLevel::Error, __VA_ARGS__)
#define CSYS_CRITICAL(...)      ::csys::Log::Client(::csys::LogLevel::Critical, __VA_ARGS__)

#ifdef CSYS_RELEASE
    #undef CSYS_CORE_TRACE
    #undef CSYS_TRACE
    #define CSYS_CORE_TRACE(...) ((void)0)
    #define CSYS_TRACE(...) ((void)0)
#endif
#include "../pch.hpp"
#include "csys/core/log.hpp"

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

namespace csys {

namespace {

struct LogState {
    std::shared_ptr<spdlog::logger> coreLogger;
    std::shared_ptr<spdlog::logger> clientLogger;
    bool initialized = false;
};

LogState& GetLogState() {
    static LogState state;
    return state;
}

spdlog::level::level_enum ToSpdlogLevel(LogLevel level) {
    switch (level) {
        case LogLevel::Trace:    return spdlog::level::trace;
        case LogLevel::Info:     return spdlog::level::info;
        case LogLevel::Warn:     return spdlog::level::warn;
        case LogLevel::Error:    return spdlog::level::err;
        case LogLevel::Critical: return spdlog::level::critical;
    }
    return spdlog::level::info;
}

} // namespace

void Log::Init() {
    LogState& state = GetLogState();
    if (state.initialized) {
        return;
    }

    spdlog::set_pattern("%^[%T] [%n] [%l] %v%$");

    state.coreLogger = spdlog::stdout_color_mt("engine");
    state.coreLogger->set_level(spdlog::level::trace);

    state.clientLogger = spdlog::stdout_color_mt("app");
    state.clientLogger->set_level(spdlog::level::trace);

    state.initialized = true;
}

void Log::Shutdown() {
    LogState& state = GetLogState();
    if (!state.initialized) {
        return;
    }

    if (state.coreLogger) {
        state.coreLogger->flush();
    }
    if (state.clientLogger) {
        state.clientLogger->flush();
    }

    state.coreLogger.reset();
    state.clientLogger.reset();
    spdlog::shutdown();

    state.initialized = false;
}

bool Log::IsInitialized() {
    return GetLogState().initialized;
}

void Log::LogCore(LogLevel level, std::string_view message) {
    LogState& state = GetLogState();
    if (!state.initialized || !state.coreLogger) {
        return;
    }
    state.coreLogger->log(ToSpdlogLevel(level), message);
}

void Log::LogClient(LogLevel level, std::string_view message) {
    LogState& state = GetLogState();
    if (!state.initialized || !state.clientLogger) {
        return;
    }
    state.clientLogger->log(ToSpdlogLevel(level), message);
}

} // namespace csys
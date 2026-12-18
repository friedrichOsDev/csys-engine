#pragma once
// IWYU pragma: private, include <csys/csys.hpp>

#include "base.hpp"
#include "log.hpp" // IWYU pragma: keep

#include <filesystem> // IWYU pragma: keep

#ifdef CSYS_ENABLE_ASSERTS

	#define CSYS_INTERNAL_ASSERT_IMPL(type, check, msg, ...) \
		{ \
			if (!(check)) { \
				CSYS##type##ERROR(msg, __VA_ARGS__); \
				CSYS_DEBUGBREAK(); \
			} \
		}

	#define CSYS_INTERNAL_ASSERT_WITH_MSG(type, check, ...) \
		CSYS_INTERNAL_ASSERT_IMPL(type, check, "Assertion failed: {0}", __VA_ARGS__)

	#define CSYS_INTERNAL_ASSERT_NO_MSG(type, check) \
		CSYS_INTERNAL_ASSERT_IMPL(type, check, "Assertion '{0}' failed at {1}:{2}", CSYS_STRINGIFY_MACRO(check), std::filesystem::path(__FILE__).filename().string(), __LINE__)

	#define CSYS_INTERNAL_ASSERT_GET_MACRO_NAME(arg1, arg2, macro, ...) macro
	#define CSYS_INTERNAL_ASSERT_GET_MACRO(...) \
		CSYS_EXPAND_MACRO(CSYS_INTERNAL_ASSERT_GET_MACRO_NAME(__VA_ARGS__, CSYS_INTERNAL_ASSERT_WITH_MSG, CSYS_INTERNAL_ASSERT_NO_MSG))

	#define CSYS_ASSERT(...) CSYS_EXPAND_MACRO(CSYS_INTERNAL_ASSERT_GET_MACRO(__VA_ARGS__)(_, __VA_ARGS__))
	#define CSYS_CORE_ASSERT(...) CSYS_EXPAND_MACRO(CSYS_INTERNAL_ASSERT_GET_MACRO(__VA_ARGS__)(_CORE_, __VA_ARGS__))

#else
	#define CSYS_ASSERT(...)
	#define CSYS_CORE_ASSERT(...)
#endif
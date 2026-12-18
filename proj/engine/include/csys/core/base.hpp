#pragma once
// IWYU pragma: private, include <csys/csys.hpp>

#include "platform.h"

#include <atomic>
#include <memory>

#ifdef CSYS_DEBUG
	#if defined(CSYS_PLATFORM_LINUX)
		#include <signal.h>
		#define CSYS_DEBUGBREAK() raise(SIGTRAP)
	#else
		#error "Platform doesn't support debugbreak yet!"
	#endif
	#define CSYS_ENABLE_ASSERTS 1
#else
	#define CSYS_DEBUGBREAK()
#endif

#define CSYS_EXPAND_MACRO(x) x
#define CSYS_STRINGIFY_MACRO(x) #x

#define BIT(x) (1 << x)
#define CSYS_BIND_EVENT_FN(fn) [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }

namespace csys {

	// Scope (unique_ptr)
	template<typename T>
	using Scope = std::unique_ptr<T>;
	template<typename T, typename ... Args>
	constexpr Scope<T> CreateScope(Args&& ... args) {
		return std::make_unique<T>(std::forward<Args>(args)...);
	}

	// Ref (shared_ptr)
	template<typename T>
	using Ref = std::shared_ptr<T>;
	template<typename T, typename ... Args>
	constexpr Ref<T> CreateRef(Args&& ... args) {
		return std::make_shared<T>(std::forward<Args>(args)...);
	}

	// Atomic (atomic)
	template<typename T>
	using Atomic = std::atomic<T>;
	template<typename T>
	inline T AtomicRead(const Atomic<T>& target) noexcept {
		return target.load(std::memory_order_relaxed);
	}
	template<typename T>
	inline void AtomicWrite(Atomic<T>& target, T value) noexcept {
		target.store(value, std::memory_order_relaxed);
	}

} // namespace csys

#include "log.hpp"    // IWYU pragma: export
#include "assert.hpp" // IWYU pragma: export

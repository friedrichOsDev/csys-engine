#include "../pch.hpp"
#include "csys/core/window.hpp"

#ifdef CSYS_PLATFORM_LINUX
	#include "csys/platform/linux/linux_window.hpp"
#endif

namespace csys {

Scope<Window> Window::Create(const WindowProps& props) {
    #ifdef CSYS_PLATFORM_LINUX
        return CreateScope<LinuxWindow>(props);
    #else
        CSYS_CORE_ASSERT(false, "Unknown platform!");
        throw std::runtime_error("Unknown platform!");
        return nullptr;
    #endif
}

} // namespace csys
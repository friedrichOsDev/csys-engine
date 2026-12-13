#include "../pch.hpp" // IWYU pragma: keep
#include "csys/core/log.hpp"
#include "csys/core/application.hpp"
#include "csys/events/event.hpp"

namespace csys {

Application::Application() {
    CSYS_CORE_TRACE("Application created");
}

Application::~Application() {
    CSYS_CORE_TRACE("Application destroyed");
}

void Application::OnEvent(Event &e) {
    csys::EventDispatcher dispatcher(e);
}

void Application::Run() {
    // while (IsRunning()) {}
}

} // namespace csys
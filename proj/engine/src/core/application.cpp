#include "../pch.hpp" // IWYU pragma: keep
#include "csys/core/log.hpp"
#include "csys/core/application.hpp"
#include "csys/events/event.hpp"
#include "csys/events/application_event.hpp"
#include "csys/events/key_event.hpp"

namespace csys {

Application::Application() {
    m_Window = Window::Create(WindowProps{"CSYS Window Test", 1280, 720});
    m_Window->SetEventCallback(CSYS_BIND_EVENT_FN(Application::OnEvent));
    CSYS_CORE_TRACE("Application created");
}

Application::~Application() {
    CSYS_CORE_TRACE("Application destroyed");
}

void Application::OnEvent(Event &e) {
    EventDispatcher dispatcher(e);
    dispatcher.Dispatch<WindowCloseEvent>([this](WindowCloseEvent&) {
        RequestStop();
        return true;
    });
    dispatcher.Dispatch<KeyPressedEvent>([this](KeyPressedEvent& keyEvent) {
        CSYS_CORE_TRACE("{}", keyEvent);
        if (keyEvent.GetKeyCode() == Key::Escape) {
            RequestStop();
            return true;
        }
        return false;
    });
}

void Application::Run() {
    while (IsRunning()) {
        if (m_Window) {
            m_Window->OnUpdate();
        }
    }
}

} // namespace csys
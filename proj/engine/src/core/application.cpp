#include "../pch.hpp" // IWYU pragma: keep
#include "csys/core/log.hpp"
#include "csys/core/application.hpp"
#include "csys/events/event.hpp"
#include "csys/events/key_event.hpp"
#include "csys/events/mouse_event.hpp"
#include <csys/core/base.h>

namespace csys {

Application::Application() {
    CSYS_CORE_TRACE("Application created");
}

Application::~Application() {
    CSYS_CORE_TRACE("Application destroyed");
}

void Application::OnEvent(Event &e) {
    csys::EventDispatcher dispatcher(e);
    dispatcher.Dispatch<csys::KeyPressedEvent>(
        [this](csys::KeyPressedEvent& keyEvent) {
            CSYS_INFO("{}", keyEvent.ToString());
            if (keyEvent.GetKeyCode() == csys::Key::Escape) {
                RequestStop();
                return true;
            }
            return false;
        });
    dispatcher.Dispatch<csys::MouseMovedEvent>(
        [](csys::MouseMovedEvent& mouseEvent) {
            CSYS_INFO("{}", mouseEvent.ToString());
            return true;
        }
    );
}

void Application::Run() {
    int i = 0;
    while (IsRunning()) {
        i++;
    
        if (i == 1000) {
            KeyPressedEvent keyEvent(Key::Escape, false);
            CSYS_INFO("{}", keyEvent);

            Event& baseRef = keyEvent;
            CSYS_TRACE("Base event: {}", baseRef);
            
            MouseMovedEvent moveEvent(222.4f, 444.2f);
            OnEvent(moveEvent);
            KeyPressedEvent escapeEvent(Key::Escape, false);
            OnEvent(escapeEvent);
        }
    }
}

}
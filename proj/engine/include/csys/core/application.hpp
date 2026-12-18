#pragma once
// IWYU pragma: private, include <csys/csys.hpp>

#include "csys/core/base.hpp"
#include "csys/events/event.hpp"
#include "csys/core/window.hpp"

namespace csys {

class Application {
public:
    Application();
    virtual ~Application();

    void OnEvent(Event& e);

    // prevents accidental copying when using unique pointers
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;
    Application(Application&&) = delete;
    Application& operator=(Application&&) = delete;

    virtual void Run();
    void RequestStop() { AtomicWrite(m_Running, false); }
    bool IsRunning() const { return AtomicRead(m_Running); }

private:
    Atomic<bool> m_Running{true};
    Scope<Window> m_Window;
};

Scope<Application> CreateApplication();

} // namespace csys
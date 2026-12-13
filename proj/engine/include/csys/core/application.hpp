#pragma once
// IWYU pragma: private, include <csys/csys.hpp>

#include <atomic>
#include <csys/events/event.hpp>
#include <memory>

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
    void RequestStop() { m_Running.store(false, std::memory_order_relaxed); }
    bool IsRunning() const { return m_Running.load(std::memory_order_relaxed); }

private:
    std::atomic<bool> m_Running{true};
};

std::unique_ptr<Application> CreateApplication();

} // namespace csys
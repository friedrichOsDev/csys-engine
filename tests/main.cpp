#include <csys/csys.hpp>

#include <cstdlib>
#include <iostream>

namespace {

int failures = 0;

void Check(bool condition, const char* description) {
    if (condition) {
        std::cout << "[PASS] " << description << '\n';
        return;
    }

    std::cerr << "[FAIL] " << description << '\n';
    ++failures;
}

} // namespace

int main() {
    csys::KeyPressedEvent keyPressed(csys::Key::Escape, true);
    Check(keyPressed.GetEventType() == csys::EventType::KeyPressed, "KeyPressed event type");
    Check(keyPressed.GetKeyCode() == csys::Key::Escape, "KeyPressed key code");
    Check(keyPressed.IsRepeat(), "KeyPressed repeat flag");
    Check(keyPressed.IsInCategory(csys::EventCategoryKeyboard), "KeyPressed keyboard category");
    Check(keyPressed.IsInCategory(csys::EventCategoryInput), "KeyPressed input category");

    csys::WindowResizeEvent resize(1920, 1080);
    Check(resize.GetWidth() == 1920, "WindowResize width");
    Check(resize.GetHeight() == 1080, "WindowResize height");
    Check(resize.IsInCategory(csys::EventCategoryApplication), "WindowResize application category");

    bool dispatched = false;
    csys::EventDispatcher dispatcher(keyPressed);
    Check(dispatcher.Dispatch<csys::KeyPressedEvent>(
              [&](csys::KeyPressedEvent& event) {
                  dispatched = event.IsRepeat();
                  return true;
              }),
          "EventDispatcher dispatches matching events");
    Check(dispatched, "EventDispatcher provides the concrete event");
    Check(keyPressed.Handled, "EventDispatcher marks handled events");

    csys::WindowProps defaultProps;
    Check(defaultProps.Title == "CSYS Engine", "Default WindowProps title");
    Check(defaultProps.Width == 1600, "Default WindowProps width");
    Check(defaultProps.Height == 900, "Default WindowProps height");

    csys::Scope<int> scope = csys::CreateScope<int>(42);
    Check(scope && *scope == 42, "CreateScope creates an owned value");

    csys::Atomic<int> atomic{1};
    csys::AtomicWrite(atomic, 7);
    Check(csys::AtomicRead(atomic) == 7, "AtomicRead and AtomicWrite");

    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

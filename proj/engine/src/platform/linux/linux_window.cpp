#include "../../pch.hpp"
#include "csys/platform/linux/linux_window.hpp"

#include "csys/events/application_event.hpp"
#include "csys/events/key_event.hpp"
#include "csys/events/mouse_event.hpp"

#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <stdexcept>

namespace csys {

namespace {

uint8_t s_GLFWWindowCount = 0;

void GLFWErrorCallback(int error, const char* description) {
    CSYS_CORE_ERROR("GLFW Error ({0}): {1}", error, description);
}

} // namespace

LinuxWindow::LinuxWindow(const WindowProps& props) {
    Init(props);
}

LinuxWindow::~LinuxWindow() {
    Shutdown();
}

void LinuxWindow::Init(const WindowProps& props) {
    m_Data.Title = props.Title;
    m_Data.Width = props.Width;
    m_Data.Height = props.Height;

    CSYS_CORE_INFO("Creating window {0} ({1}, {2})", props.Title, props.Width, props.Height);

    if (s_GLFWWindowCount == 0) {
        glfwSetErrorCallback(GLFWErrorCallback);
        int success = glfwInit();
        CSYS_CORE_ASSERT(success, "Could not initialize GLFW!");
        if (!success) {
            throw std::runtime_error("Could not initialize GLFW!");
        }
        (void)success;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_Window = glfwCreateWindow(
        static_cast<int>(props.Width),
        static_cast<int>(props.Height),
        m_Data.Title.c_str(),
        nullptr,
        nullptr);

    CSYS_CORE_ASSERT(m_Window != nullptr, "Could not create GLFW window!");
    if (m_Window == nullptr) {
        glfwTerminate();
        throw std::runtime_error("Could not create GLFW window!");
    }
    ++s_GLFWWindowCount;

    glfwMakeContextCurrent(m_Window);
    glfwSetWindowUserPointer(m_Window, &m_Data);
    SetVSync(true);

    // Callbacks wie bisher; ggf. `if (data.EventCallback)` prüfen
    glfwSetWindowSizeCallback(m_Window, [](GLFWwindow* window, int width, int height) {
        WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        data.Width = static_cast<uint32_t>(width);
        data.Height = static_cast<uint32_t>(height);

        WindowResizeEvent event(data.Width, data.Height);
        if (data.EventCallback) {
            data.EventCallback(event);
        }
    });

    glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window) {
        WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        WindowCloseEvent event;
        if (data.EventCallback) {
            data.EventCallback(event);
        }
    });

    glfwSetKeyCallback(m_Window, [](GLFWwindow* window, int key, int scancode, int action, int mods) {
        (void)scancode;
        (void)mods;

        WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

        switch (action) {
            case GLFW_PRESS: {
                KeyPressedEvent event(static_cast<KeyCode>(key), false);
                if (data.EventCallback) {
                    data.EventCallback(event);
                }
                break;
            }
            case GLFW_RELEASE: {
                KeyReleasedEvent event(static_cast<KeyCode>(key));
                if (data.EventCallback) {
                    data.EventCallback(event);
                }
                break;
            }
            case GLFW_REPEAT: {
                KeyPressedEvent event(static_cast<KeyCode>(key), true);
                if (data.EventCallback) {
                    data.EventCallback(event);
                }
                break;
            }
            default:
                break;
        }
    });

    glfwSetCharCallback(m_Window, [](GLFWwindow* window, unsigned int keycode) {
        WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        KeyTypedEvent event(static_cast<KeyCode>(keycode));
        if (data.EventCallback) {
            data.EventCallback(event);
        }
    });

    glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* window, int button, int action, int mods) {
        (void)mods;

        WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

        switch (action) {
            case GLFW_PRESS: {
                MouseButtonPressedEvent event(static_cast<MouseCode>(button));
                if (data.EventCallback) {
                    data.EventCallback(event);
                }
                break;
            }
            case GLFW_RELEASE: {
                MouseButtonReleasedEvent event(static_cast<MouseCode>(button));
                if (data.EventCallback) {
                    data.EventCallback(event);
                }
                break;
            }
            default:
                break;
        }
    });

    glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double xOffset, double yOffset) {
        WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        MouseScrolledEvent event(static_cast<float>(xOffset), static_cast<float>(yOffset));
        if (data.EventCallback) {
            data.EventCallback(event);
        }
    });

    glfwSetCursorPosCallback(m_Window, [](GLFWwindow* window, double xPos, double yPos) {
        WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));
        MouseMovedEvent event(static_cast<float>(xPos), static_cast<float>(yPos));
        if (data.EventCallback) {
            data.EventCallback(event);
        }
    });
}

void LinuxWindow::Shutdown() {
    if (m_Window != nullptr) {
        glfwDestroyWindow(m_Window);
        m_Window = nullptr;
        --s_GLFWWindowCount;
    }

    if (s_GLFWWindowCount == 0) {
        glfwTerminate();
    }
}

void LinuxWindow::OnUpdate() {
    glfwPollEvents();

    glClearColor(0.12f, 0.15f, 0.22f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glfwSwapBuffers(m_Window);
}

void LinuxWindow::SetVSync(bool enabled) {
    glfwSwapInterval(enabled ? 1 : 0);
    m_Data.VSync = enabled;
}

bool LinuxWindow::IsVSync() const {
    return m_Data.VSync;
}

} // namespace csys
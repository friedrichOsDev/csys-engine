#pragma once

#include "csys/core/window.hpp"

struct GLFWwindow;

namespace csys {

class LinuxWindow : public Window {
public:
    explicit LinuxWindow(const WindowProps& props);
    ~LinuxWindow() override;

    void OnUpdate() override;

    uint32_t GetWidth() const override { return m_Data.Width; }
    uint32_t GetHeight() const override { return m_Data.Height; }

    void SetEventCallback(const EventCallbackFn& callback) override { m_Data.EventCallback = callback; }
    void SetVSync(bool enabled) override;
    bool IsVSync() const override;

    void* GetNativeWindow() const override { return m_Window; }

private:
    void Init(const WindowProps& props);
    void Shutdown();

    GLFWwindow* m_Window = nullptr;

    struct WindowData {
        std::string Title;
        uint32_t Width = 0;
        uint32_t Height = 0;
        bool VSync = true;

        EventCallbackFn EventCallback;
    };

    WindowData m_Data;
};

} // namespace csys
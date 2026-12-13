#include "../pch.hpp" // IWYU pragma: keep
#include <csys/core/log.hpp>
#include "csys/core/application.hpp"

namespace csys {

Application::Application() {
    CSYS_CORE_TRACE("Application created");
}

Application::~Application() {
    CSYS_CORE_TRACE("Application destroyed");
}

void Application::Run() {
    int i = 0;
    while (IsRunning()) {
        i++;
        if (i == 1000) {
            RequestStop();
        }
    }
}

}
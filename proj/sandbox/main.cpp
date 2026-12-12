#include <csys/csys.hpp>

int main() {

    csys::Log::Init();
    CSYS_INFO("Sandbox has started.");
    for (int i = 0; i < 10; i++) {
        CSYS_CORE_TRACE("{}", i);
    }
    csys::Log::Shutdown();

    return 0;
}
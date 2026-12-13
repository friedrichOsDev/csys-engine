#include "../pch.hpp"
#include "csys/core/entrypoint.hpp"
#include "csys/core/log.hpp"

#ifdef CSYS_PLATFORM_LINUX

int main(int argc, char** argv) {
    (void)argc;
    (void)argv;

    csys::Log::Init();

    {
        auto app = csys::CreateApplication();
        if (app) {
            app->Run();
        }
    }

    csys::Log::Shutdown();
    return 0;
}

#endif
#pragma once

#if defined(_WIN32)
    #error "Windows is not supported yet!"
#elif defined(__APPLE__) || defined(__MACH__)
    #error "Apple platforms are not supported yet!"
#elif defined(__ANDROID__)
    #error "Android is not supported yet!"
#elif defined(__linux__)
    #define CSYS_PLATFORM_LINUX 1
#else
    #error "Unknown platform!"
#endif
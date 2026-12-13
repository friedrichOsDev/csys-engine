#pragma once

#include "csys/core/application.hpp"
#include "csys/core/platform.h"

#include <memory>

#ifdef CSYS_PLATFORM_LINUX

namespace csys {
    std::unique_ptr<Application> CreateApplication();
} // namespace csys

#endif
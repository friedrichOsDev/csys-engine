#pragma once

#include "csys/core/application.hpp"
#include "csys/core/base.hpp"
#include "csys/core/platform.h"

#ifdef CSYS_PLATFORM_LINUX

namespace csys {
    Scope<Application> CreateApplication();
} // namespace csys

#endif
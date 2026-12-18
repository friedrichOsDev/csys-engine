add_library(engine STATIC
    src/core/log.cpp
    src/core/application.cpp
    src/core/entrypoint.cpp
    src/platform/linux/linux_window.cpp
    src/core/window.cpp
)

add_library(csys::engine ALIAS engine)

target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_precompile_headers(engine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/pch.hpp
)

find_package(OpenGL REQUIRED)

target_link_libraries(engine
    PRIVATE
        spdlog::spdlog
        glfw
        OpenGL::GL
)

target_compile_definitions(engine PUBLIC
    $<$<CONFIG:Debug>:CSYS_DEBUG>
    $<$<CONFIG:Release>:CSYS_RELEASE>
)

csys_set_project_warnings(engine)
csys_enable_sanitizers(engine)

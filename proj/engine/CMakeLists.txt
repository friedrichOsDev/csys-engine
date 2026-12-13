add_library(engine STATIC
    src/core/log.cpp
    src/core/application.cpp
    src/core/entrypoint.cpp
)

add_library(csys::engine ALIAS engine)

target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_precompile_headers(engine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/pch.hpp
)

target_link_libraries(engine PRIVATE
    spdlog::spdlog
)

target_compile_definitions(engine PUBLIC
    $<$<CONFIG:Debug>:CSYS_DEBUG>
    $<$<CONFIG:Release>:CSYS_RELEASE>
)

csys_set_project_warnings(engine)
csys_enable_sanitizers(engine)
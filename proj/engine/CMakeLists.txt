add_library(engine STATIC
    src/engine.cpp
)

add_library(csys-engine::engine ALIAS engine)

target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(engine PUBLIC
    $<$<CONFIG:Debug>:CSYS_DEBUG>
    $<$<CONFIG:Release>:CSYS_RELEASE>
)
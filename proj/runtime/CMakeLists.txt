add_executable(runtime
    main.cpp
)

target_link_libraries(runtime PRIVATE
    csys::engine
)

csys_set_project_warnings(runtime)
csys_enable_sanitizers(runtime)
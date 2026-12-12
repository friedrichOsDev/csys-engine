add_executable(sandbox
    main.cpp
)

target_link_libraries(sandbox PRIVATE
    csys::engine
)

csys_set_project_warnings(sandbox)
csys_enable_sanitizers(sandbox)
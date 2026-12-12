add_executable(editor
    main.cpp
)

target_link_libraries(editor PRIVATE
    csys::engine
)

csys_set_project_warnings(editor)
csys_enable_sanitizers(editor)
add_executable(csys_tests
    main.cpp
)

target_link_libraries(csys_tests PRIVATE
    csys::engine
)

csys_set_project_warnings(csys_tests)
csys_enable_sanitizers(csys_tests)

add_test(NAME csys_tests COMMAND csys_tests)

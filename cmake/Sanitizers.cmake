function(csys_enable_sanitizers target_name)
    if(NOT CSYS_ENABLE_SANITIZERS)
        return()
    endif()

    if(MSVC)
        target_compile_options(${target_name} PRIVATE /fsanitize=address /Zi)
        target_link_options(${target_name} PRIVATE /DEBUG)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        set(SANITIZER_FLAGS
            -fsanitize=address,undefined
            -fno-omit-frame-pointer
            -fno-sanitize-recover=all
        )
        target_compile_options(${target_name} PRIVATE ${SANITIZER_FLAGS} -g)
        target_link_options(${target_name} PRIVATE ${SANITIZER_FLAGS})
    endif()
endfunction()
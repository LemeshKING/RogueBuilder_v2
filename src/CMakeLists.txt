add_subdirectory(engine)
add_subdirectory(sdk)

if(RB_BUILD_EDITOR)
    add_subdirectory(editor)
endif()

if(RB_BUILD_RUNTIME)
    add_subdirectory(runtime)
endif()

if(RB_BUILD_TOOLS)
    add_subdirectory(tools)
endif()
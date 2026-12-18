add_library(platform STATIC
    src/mw_platform.c
    src/mw_shell_glfw.c
)

target_include_directories(platform
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(platform PRIVATE
    core
    glfw
)
add_executable(
    ping-pong

    src/main.cpp
    src/PongGame.cpp
    src/PongMatch.cpp
)

target_compile_features(
    ping-pong

    PRIVATE
        cxx_std_20
)

target_link_libraries(
    ping-pong

    PRIVATE
        forge2d
)

# ------------------------------------------------
# Compiler Warnings
# ------------------------------------------------

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(
        ping-pong

        PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
elseif(MSVC)
    target_compile_options(
        ping-pong

        PRIVATE
        /W4
    )
endif()

forge2d_copy_shaders(ping-pong)
add_custom_command(TARGET ping-pong POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:ping-pong>/assets"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${PROJECT_SOURCE_DIR}/engine/assets/pixelfont.ttf"
        "$<TARGET_FILE_DIR:ping-pong>/assets/pixelfont.ttf"
    VERBATIM
)

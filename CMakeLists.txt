cmake_minimum_required(VERSION 3.21)
project(artillery CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# -DNO_CONSOLE=ON    прячет чёрное окно консоли (для финальной версии)
# -DFULL_STATIC=ON   пытается собрать один play.exe без DLL
# -DSANITIZE=ON      включает санитайзеры (UBSan / ASan) для тестов и логики
option(NO_CONSOLE "Hide console window" OFF)
option(FULL_STATIC "Link the C++ runtime statically (single exe)" OFF)
option(SANITIZE "Enable sanitizers for game_core and tests" OFF)

# SFML линкуется статически: файлы sfml-*.dll не нужны
set(SFML_STATIC_LIBRARIES TRUE)
find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

set(COMMON_WARNINGS -Wall -Wextra -Wpedantic -Wshadow)

add_library(game_core STATIC
    Game/Math/Validation.cpp
    Game/Math/Circle.cpp
    Game/Math/Rectangle.cpp
    Game/Math/Hill.cpp
    Game/Math/Trajectory.cpp
    Game/Math/Collision.cpp
    Game/Math/Attenuation.cpp
    Game/Entities/Block.cpp
    Game/Entities/Target.cpp
    Game/Entities/Cannon.cpp
    Game/Entities/Explosion.cpp
    Game/Projectiles/Projectile.cpp
    Game/Projectiles/LightBall.cpp
    Game/Projectiles/HeavyBall.cpp
    Game/Projectiles/PiercingBall.cpp
    Game/Projectiles/Ammo.cpp
    Game/SlingAim.cpp
    Game/Level.cpp
    Game/Levels.cpp
    Game/LevelBuilder.cpp
)
target_compile_options(game_core PRIVATE ${COMMON_WARNINGS})


if(SANITIZE)
    target_compile_options(game_core PRIVATE -fsanitize=undefined -fno-omit-frame-pointer)
    target_link_options(game_core PRIVATE -fsanitize=undefined)
endif()

add_executable(play
    play.cpp
    Graphics/App.cpp
)
target_link_libraries(play PRIVATE game_core SFML::Graphics SFML::Window SFML::System)
target_compile_options(play PRIVATE ${COMMON_WARNINGS})

if(NO_CONSOLE)
    set_target_properties(play PROPERTIES WIN32_EXECUTABLE ON)
endif()

if(FULL_STATIC)
    # stub.cpp создаёт __imp_wctob / __imp_btowc, которых не хватает статическому libstdc++
    target_sources(play PRIVATE stub.cpp)
    target_link_options(play PRIVATE -static -static-libgcc -static-libstdc++)
elseif(MINGW)
    # Три DLL рантайма GCC лежат рядом с компилятором
    get_filename_component(MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
    set(RUNTIME_DLLS
        "${MINGW_BIN}/libstdc++-6.dll"
        "${MINGW_BIN}/libgcc_s_seh-1.dll"
        "${MINGW_BIN}/libwinpthread-1.dll")

    # после сборки кладём их рядом с play.exe, чтобы он запускался и вне MSYS2
    add_custom_command(TARGET play POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${RUNTIME_DLLS} $<TARGET_FILE_DIR:play>)

    install(FILES ${RUNTIME_DLLS} DESTINATION .)
endif()

# cmake --install build --prefix release  собирает чистую папку для отправки
install(TARGETS play RUNTIME DESTINATION .)
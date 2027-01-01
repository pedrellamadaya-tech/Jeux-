cmake_minimum_required(VERSION 3.16)
project(BeastfrontNative LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(raylib CONFIG REQUIRED)

add_executable(BeastfrontNative
    main.cpp
    src/Arme.cpp
    src/Bazooka.cpp
    src/CarteDestructible.cpp
    src/Combattant.cpp
    src/Ennemi.cpp
    src/FusilPrecision.cpp
    src/Grenade.cpp
    src/Grappin.cpp
    src/Mitraillette.cpp
    src/Projectile.cpp
    src/SystemeParticules.cpp
    src/Ver.cpp
)
target_include_directories(BeastfrontNative PRIVATE include)
target_link_libraries(BeastfrontNative PRIVATE raylib)
if(MSVC)
    target_compile_options(BeastfrontNative PRIVATE /W4 /permissive-)
else()
    target_compile_options(BeastfrontNative PRIVATE -Wall -Wextra -Wpedantic)
endif()

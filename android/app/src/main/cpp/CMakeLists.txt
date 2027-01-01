cmake_minimum_required(VERSION 3.22.1)
project(BEASTFRONT_ANDROID LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(PLATFORM Android CACHE STRING "raylib target platform" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(raylib)

# raymob supplies the Android NativeActivity/JNI bridge used by this template.
# Pinning the commit keeps Android builds reproducible.
FetchContent_Declare(
    raymob_source
    GIT_REPOSITORY https://github.com/Bigfoot71/raymob.git
    GIT_TAG 6ff85822872391f399c80771981d8ce25e0a4cfd
)
FetchContent_GetProperties(raymob_source)
if(NOT raymob_source_POPULATED)
    FetchContent_Populate(raymob_source)
endif()

set(RAYMOB_DIR
    "${raymob_source_SOURCE_DIR}/app/src/main/cpp/deps/raymob")

add_library(raymoblib STATIC
    "${RAYMOB_DIR}/helper.c"
    "${RAYMOB_DIR}/sensor.c"
    "${RAYMOB_DIR}/vibrator.c"
    "${RAYMOB_DIR}/display.c"
    "${RAYMOB_DIR}/soft_keyboard.c"
    "${RAYMOB_DIR}/callback.c"
)
target_include_directories(raymoblib PUBLIC
    "${RAYMOB_DIR}"
    "${raylib_SOURCE_DIR}/src"
    "${CMAKE_ANDROID_NDK}/sources/android/native_app_glue"
)
target_compile_definitions(raymoblib PRIVATE PLATFORM_ANDROID)
target_link_libraries(raymoblib PUBLIC raylib log android)

get_filename_component(BEASTFRONT_ROOT
    "${CMAKE_CURRENT_LIST_DIR}/../../../../.." ABSOLUTE)
file(GLOB BEASTFRONT_SOURCES CONFIGURE_DEPENDS
    "${BEASTFRONT_ROOT}/src/*.cpp")

add_library(beastfront SHARED
    "${BEASTFRONT_ROOT}/main.cpp"
    ${BEASTFRONT_SOURCES}
    "${CMAKE_ANDROID_NDK}/sources/android/native_app_glue/android_native_app_glue.c"
)

target_include_directories(beastfront PRIVATE
    "${BEASTFRONT_ROOT}/include"
    "${CMAKE_ANDROID_NDK}/sources/android/native_app_glue"
)
target_compile_definitions(beastfront PRIVATE PLATFORM_ANDROID)
target_link_libraries(beastfront PRIVATE
    raylib
    raymoblib
    android
    log
    EGL
    GLESv2
    OpenSLES
    dl
)
target_link_options(beastfront PRIVATE "-u" "ANativeActivity_onCreate")

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(beastfront PRIVATE
        $<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>
    )
endif()

cmake_minimum_required(VERSION 4.2)
project(KotonoInput LANGUAGES C CXX)

add_library(KotonoInput STATIC)

target_compile_features(KotonoInput PUBLIC cxx_std_23)

set_target_properties(KotonoInput PROPERTIES FOLDER "KotonoEngine/Core")

set(KINPUT_PUBLIC_HEADERS
    "Public/InputHoldAction/InputHoldAction.h"
    "Public/InputState.h"
    "Public/Keyboard/Key.h"
    "Public/Keyboard/Keyboard.h"
    "Public/Modifier.h"
    "Public/Mouse/Button.h"
    "Public/Mouse/CursorStyle.h"
    "Public/Mouse/Mouse.h"
)
set(KINPUT_SOURCES
    "Private/InputHoldAction/InputHoldAction.cpp"
    "Private/Keyboard/Keyboard.cpp"
    "Private/Mouse/Mouse.cpp"
)

target_sources(KotonoInput
    PRIVATE
        ${KINPUT_SOURCES}
    PUBLIC FILE_SET HEADERS
        BASE_DIRS Public
        FILES ${KINPUT_PUBLIC_HEADERS}
)

target_include_directories(KotonoInput
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Private"
)

target_link_libraries(KotonoInput PRIVATE
    KotonoPlatform
)

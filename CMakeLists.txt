cmake_minimum_required(VERSION 3.20)
project(GAMETRA LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB GAME_SOURCES CONFIGURE_DEPENDS src/Games/*/*.cpp)
add_library(games STATIC ${GAME_SOURCES})

add_executable(gametra src/Games/main.cpp)
target_link_libraries(gametra PRIVATE games)
set(APPS gametra)

if(WIN32)
    enable_language(RC)
    add_executable(gametra_gui WIN32 gui/WinMain.cpp gui/app.rc)
    target_include_directories(gametra_gui PRIVATE ${CMAKE_SOURCE_DIR})
    target_link_libraries(gametra_gui PRIVATE games gdiplus gdi32 user32 winmm)
    list(APPEND APPS gametra_gui)
endif()

if(MSVC)
    target_compile_options(games PRIVATE /utf-8)
    foreach(app ${APPS})
        target_compile_options(${app} PRIVATE /utf-8)
    endforeach()
elseif(MINGW)
    foreach(app ${APPS})
        target_link_options(${app} PRIVATE -static)
    endforeach()
endif()

# Put the programs in the project root, next to assets and dic.txt
set_target_properties(${APPS} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_SOURCE_DIR}>")
configure_file(src/Games/dic.txt ${CMAKE_SOURCE_DIR}/dic.txt COPYONLY)

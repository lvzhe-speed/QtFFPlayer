cmake_minimum_required(VERSION 3.18)
project(imxMusicPlayer)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)
add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
set(CMAKE_PREFIX_PATH "E:/Qt/Qt5.14.2/5.14.2/msvc2017_64")
find_package(Qt5 COMPONENTS
        Core
        Gui
        Widgets
        Multimedia
        Network
        REQUIRED)
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/FFMPEG/lib
                 ${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.10/lib/x64
            )
set(PROJECT_ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR})
# 使用 CONFIGURE_DEPENDS 自动跟踪新文件
file(GLOB_RECURSE SRC_FILES CONFIGURE_DEPENDS
        "${PROJECT_ROOT_DIR}/GUI/MainControl/*.cpp"
        "${PROJECT_ROOT_DIR}/GUI/MainControl/*.h"
        "${PROJECT_ROOT_DIR}/GUI/PlayMedia/*.h"
        "${PROJECT_ROOT_DIR}/GUI/PlayMedia/*.cpp"
        "${PROJECT_ROOT_DIR}/GUI/PlayList/*.h"
        "${PROJECT_ROOT_DIR}/GUI/PlayList/*.cpp"
        "${PROJECT_ROOT_DIR}/main.cpp"
        "${PROJECT_ROOT_DIR}/res.qrc"
        "${PROJECT_ROOT_DIR}/src/*.h"
        "${PROJECT_ROOT_DIR}/src/*.cpp"
        "${PROJECT_ROOT_DIR}/GUI/MusicWidget/*.cpp"
        "${PROJECT_ROOT_DIR}/GUI/MusicWidget/*.h"
        "${PROJECT_ROOT_DIR}/GUI/VideoWidget/*.h"
        "${PROJECT_ROOT_DIR}/GUI/VideoWidget/*.cpp"
        )

# 在 IDE 中按目录结构组织文件
source_group(TREE ${PROJECT_ROOT_DIR} FILES ${SRC_FILES})
# -------------------------------- 可执行目标 --------------------------------
add_executable(${PROJECT_NAME} ${SRC_FILES} )

target_link_libraries(${PROJECT_NAME}
        avcodec
        avformat
        avutil
        swscale
        swresample
        SDL2
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::Multimedia
        Qt5::Network

        )

# 包含目录配置
target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/GUI/MainControl
        ${CMAKE_CURRENT_SOURCE_DIR}/FFMPEG/include
        ${CMAKE_CURRENT_SOURCE_DIR}/GUI/MusicWidget
        ${CMAKE_CURRENT_SOURCE_DIR}/GUI/PlayMedia
        ${CMAKE_CURRENT_SOURCE_DIR}/GUI/PlayList
        ${CMAKE_CURRENT_SOURCE_DIR}/GUI/VideoWidget
        ${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.10/include
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        )



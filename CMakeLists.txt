cmake_minimum_required(VERSION 3.16)

project(cplayer VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network)

# SQLiteCpp
set(SQLITECPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SQLITECPP_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SQLITECPP_INTERNAL_SQLITE ON CACHE BOOL "" FORCE)
add_subdirectory(SQLiteCpp)

set(PROJECT_SOURCES
    main.cpp
    main_window.cpp
    main_window.h
    main_window.ui
    playlist_handler_window.h
    playlist_handler_window.cpp
    playlist_handler_window.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(cplayer
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        track.hpp
        playlist.hpp
        database_handler.hpp
        database_handler.cpp
        track_editor_window.h track_editor_window.cpp track_editor_window.ui
        album_art_display.h album_art_display.cpp album_art_display.ui
        add_tracks_window.h add_tracks_window.cpp add_tracks_window.ui
        vlc_handler.hpp
        vlc_handler.cpp
        utility.hpp
        utility.cpp
        add_playlist_window.h add_playlist_window.cpp add_playlist_window.ui
        preferences_window.h preferences_window.cpp preferences_window.ui
        playlist_select_window.h playlist_select_window.cpp playlist_select_window.ui
        statistics_window.h statistics_window.cpp statistics_window.ui
        statistics_handler.hpp statistics_handler.cpp
        backup_handler.h
        backup_handler.cpp
        Icons/speaker.png Icons/speaker_crossed.png
        icons.qrc
        network_handler.hpp
        network_handler.cpp
        Icons/icon.png
        Fonts/ModernDOS8x16.ttf
        fonts.qrc
        Icons/speaker_crossed_white.png Icons/speaker_white.png
        help_window.h help_window.cpp help_window.ui
        versions.h
        README.md
        missing_tracks_window.h missing_tracks_window.cpp missing_tracks_window.ui
        compact_window.h compact_window.cpp compact_window.ui

    )
else()
    if(ANDROID)
        add_library(cplayer SHARED ${PROJECT_SOURCES})
    else()
        add_executable(cplayer ${PROJECT_SOURCES})
    endif()
endif()

target_link_libraries(cplayer PRIVATE
    SQLiteCpp
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Network
)

if(APPLE)
    if(${QT_VERSION} VERSION_LESS 6.1.0)
        set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.cplayer)
    endif()
    set_target_properties(cplayer PROPERTIES
        ${BUNDLE_ID_OPTION}
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
        MACOSX_BUNDLE TRUE
    )
endif()

if(WIN32)
    set_target_properties(cplayer PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

include(GNUInstallDirs)
install(TARGETS cplayer
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(cplayer)
endif()

# VLC
if(WIN32)
    set(VLC_DIR "Z:/cplayer/vlc-3.0.24-win64/vlc-3.0.24" CACHE PATH "Path to VLC 64-bit installation or SDK")

    if(EXISTS "${VLC_DIR}/sdk/include/vlc/vlc.h")
        set(VLC_INCLUDE_DIR "${VLC_DIR}/sdk/include")
    elseif(EXISTS "${VLC_DIR}/include/vlc/vlc.h")
        set(VLC_INCLUDE_DIR "${VLC_DIR}/include")
    else()
        message(FATAL_ERROR "Could not find vlc.h under VLC_DIR=${VLC_DIR}")
    endif()

    find_library(LIBVLC_LIBRARY
        NAMES vlc libvlc
        PATHS "${VLC_DIR}/sdk/lib" "${VLC_DIR}"
        NO_DEFAULT_PATH
    )
    find_library(LIBVLCCORE_LIBRARY
        NAMES vlccore libvlccore
        PATHS "${VLC_DIR}/sdk/lib" "${VLC_DIR}"
        NO_DEFAULT_PATH
    )

    if(NOT LIBVLC_LIBRARY OR NOT LIBVLCCORE_LIBRARY)
        message(FATAL_ERROR "Could not find libvlc/libvlccore in ${VLC_DIR}")
    endif()

    target_include_directories(${PROJECT_NAME} PRIVATE "${VLC_INCLUDE_DIR}")
    target_link_libraries(${PROJECT_NAME} PRIVATE "${LIBVLC_LIBRARY}" "${LIBVLCCORE_LIBRARY}")

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${VLC_DIR}/libvlc.dll"
        "${VLC_DIR}/libvlccore.dll"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${VLC_DIR}/plugins"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins"
    )
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(VLC REQUIRED libvlc)

    target_link_directories(${PROJECT_NAME} PRIVATE ${VLC_LIBRARY_DIRS})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${VLC_LIBRARIES})
    target_include_directories(${PROJECT_NAME} PRIVATE ${VLC_INCLUDE_DIRS})

    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:${PROJECT_NAME}>/libs/vlc
        COMMAND ${CMAKE_COMMAND} -E copy /usr/lib/x86_64-linux-gnu/libvlc.so.5 $<TARGET_FILE_DIR:${PROJECT_NAME}>/libs/
        COMMAND ${CMAKE_COMMAND} -E copy /usr/lib/x86_64-linux-gnu/libvlccore.so.9 $<TARGET_FILE_DIR:${PROJECT_NAME}>/libs/
        COMMAND ${CMAKE_COMMAND} -E copy_directory /usr/lib/x86_64-linux-gnu/vlc/plugins $<TARGET_FILE_DIR:${PROJECT_NAME}>/libs/vlc/plugins
    )

    set_target_properties(${PROJECT_NAME} PROPERTIES
        INSTALL_RPATH "$ORIGIN/libs"
        BUILD_WITH_INSTALL_RPATH TRUE
    )
endif()
if (LINUX)
    add_subdirectory(cplayer_installer)
endif()
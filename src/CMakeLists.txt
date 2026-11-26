cmake_minimum_required(VERSION 3.2...3.27.5)

project(super_mario)

set(CMAKE_CXX_FLAGS "-finput-charset=utf-8 -fexec-charset=utf-8")
set(CMAKE_AUTOMOC ON)

set(SOURCES main.cpp)
add_executable(${PROJECT_NAME} ${SOURCES})

if(GAME_TYPE STREQUAL "QtGame")
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    qt_add_resources(${PROJECT_NAME} "resources"
        PREFIX "/"
        BASE "${CMAKE_CURRENT_SOURCE_DIR}"
        FILES 
            images/mario.png
            images/enemy.png
            images/box.png
            images/ship.png
            images/background.png
    )
endif()

add_subdirectory(os_controls)
add_subdirectory(controller)
add_subdirectory(levels)
add_subdirectory(model)
add_subdirectory(objects)
add_subdirectory(util)

if(GAME_TYPE STREQUAL "WindowsConsole")
    add_subdirectory(ui/console) 
    target_compile_definitions(${PROJECT_NAME} PRIVATE WINDOWS_CONSOLE)
elseif(GAME_TYPE STREQUAL "LinuxConsole")
    add_subdirectory(ui/console)
    target_link_libraries(${PROJECT_NAME} ncurses pthread)
    target_compile_definitions(${PROJECT_NAME} PRIVATE LINUX_CONSOLE)
elseif(GAME_TYPE STREQUAL "QtGame")
    add_subdirectory(ui/qt)
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)
    target_compile_definitions(${PROJECT_NAME} PRIVATE QT_GAME)
    target_sources(${PROJECT_NAME} PRIVATE 
        "${CMAKE_CURRENT_SOURCE_DIR}/ui/console/console_ui_obj_rect_adapter.cpp"
    )
endif()

target_include_directories(${PROJECT_NAME} PRIVATE 
    "${CMAKE_CURRENT_SOURCE_DIR}/ui/console"
    "${CMAKE_CURRENT_SOURCE_DIR}/ui/qt"
)
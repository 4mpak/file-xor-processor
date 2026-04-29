cmake_minimum_required(VERSION 3.19)
project(testTask LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(testTask
    WIN32 MACOSX_BUNDLE

    src/main.cpp
    src/mainwindow.cpp
    src/fileprocessor.cpp
    src/fileworker.cpp
    src/mainwindow.ui

    include/mainwindow.h
    include/fileprocessor.h
    include/fileworker.h
    include/settings.h
)

target_include_directories(testTask PRIVATE include)

target_link_libraries(testTask
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS testTask
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET testTask
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

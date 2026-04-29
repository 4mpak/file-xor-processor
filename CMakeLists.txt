cmake_minimum_required(VERSION 3.19)
project(testTask LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(testTask
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    settings.h
    fileprocessor.h fileprocessor.cpp
    fileworker.h fileworker.cpp
    README.md
    .gitignore
)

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

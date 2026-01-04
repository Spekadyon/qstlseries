cmake_minimum_required(VERSION 3.31)
project(qstlseries LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

cmake_pkg_config(IMPORT stlseries REQUIRED)

qt_standard_project_setup()

qt_add_executable(qstlseries
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    qstlseries.h qstlseries.cpp
)

qt_add_translations(
    TARGETS qstlseries
    TS_FILES qstlseries_en_001.ts
)

target_link_libraries(qstlseries
    PRIVATE
    Qt::Core
    Qt::Widgets
    PkgConfig::stlseries
)

include(GNUInstallDirs)

install(TARGETS qstlseries
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET qstlseries
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

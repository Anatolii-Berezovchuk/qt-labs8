cmake_minimum_required(VERSION 3.19)
project(LR8 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(LR8
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui


    reader.h
    issue.h
    observer.h
    factory.h
    factory.cpp
    repository.cpp
    repository.h
    bookmodel.h
    bookmodel.cpp
    readermodel.h
    readermodel.cpp
    bookfilterproxy.h
    bookfilterproxy.cpp
    book.h
)

target_link_libraries(LR8
    PRIVATE
        Qt::Core
        Qt::Widgets
)

include(GNUInstallDirs)

install(TARGETS LR8
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET LR8
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

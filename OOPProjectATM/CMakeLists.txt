cmake_minimum_required(VERSION 3.19)
project(OOPProjectATM LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)

qt_standard_project_setup()

qt_add_executable(OOPProjectATM
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp mainwindow.h mainwindow.ui
    apiclient.h apiclient.cpp
    loginwindow.h loginwindow.cpp loginwindow.ui
<<<<<<< HEAD
    createnewcardwindow.h createnewcardwindow.cpp createnewcardwindow.ui
=======
    menuwindow.h menuwindow.cpp menuwindow.ui
    registerwindow.h registerwindow.cpp registerwindow.ui
    cardsinformationwindow.h cardsinformationwindow.cpp cardsinformationwindow.ui
>>>>>>> 8ee8f12efcb13733128add8adc46e0e95c0f6500


)

target_link_libraries(OOPProjectATM
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
)

install(TARGETS OOPProjectATM
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET OOPProjectATM
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

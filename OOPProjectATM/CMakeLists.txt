cmake_minimum_required(VERSION 3.19)
project(OOPProjectATM LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Network)
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets SerialPort)

qt_standard_project_setup()

qt_add_executable(OOPProjectATM
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp mainwindow.h mainwindow.ui
    apiclient.h apiclient.cpp
    loginwindow.h loginwindow.cpp loginwindow.ui
    createnewcardwindow.h createnewcardwindow.cpp createnewcardwindow.ui
    menuwindow.h menuwindow.cpp menuwindow.ui
    registerwindow.h registerwindow.cpp registerwindow.ui
    cardsinformationwindow.h cardsinformationwindow.cpp cardsinformationwindow.ui
    transactionshistorywindow.h transactionshistorywindow.cpp transactionshistorywindow.ui
    newoperationwindow.h newoperationwindow.cpp newoperationwindow.ui
    profilewindow.h profilewindow.cpp profilewindow.ui
    customerservicewindow.h customerservicewindow.cpp customerservicewindow.ui
    newwithdrawwindow.h newwithdrawwindow.cpp newwithdrawwindow.ui
    newdepositwindow.h newdepositwindow.cpp newdepositwindow.ui
    operationconfirmationwindow.h operationconfirmationwindow.cpp operationconfirmationwindow.ui
    rfidreader.h rfidreader.cpp


)

target_link_libraries(OOPProjectATM
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Network
        Qt6::Gui
        Qt6::SerialPort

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

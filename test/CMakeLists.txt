cmake_minimum_required(VERSION 3.16)

project(test_qt_app VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.4 REQUIRED COMPONENTS Core Quick)

qt_standard_project_setup()
qt_policy(SET QTP0001 NEW)

qt_add_executable(test_qt_app
    main.cpp
    TestBackend.h
)

qt_add_qml_module(test_qt_app
    URI TestQtApp
    VERSION 1.0
    RESOURCE_PREFIX /
    NO_CACHEGEN
    QML_FILES
        Main.qml
)

target_link_libraries(test_qt_app
    PRIVATE Qt6::Core
    PRIVATE Qt6::Quick
)

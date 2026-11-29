cmake_minimum_required(VERSION 3.16)

project(Z2A_Logistics LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(Z2A_Logistics
    main.cpp
    MainWindow.cpp
    MainWindow.h
    LegacyBridge.cpp
    LegacyBridge.h
)

# Uncomment this if Qt is installed without CMake package registration.
# set(CMAKE_PREFIX_PATH "C:/Qt/6.8.0/msvc2022_64")

target_link_libraries(Z2A_Logistics PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)

set_target_properties(Z2A_Logistics PROPERTIES
    WIN32_EXECUTABLE TRUE
)

include(CTest)
if(BUILD_TESTING)
    add_executable(Z2A_Logistics_PersistenceTests
        tests/PersistenceTests.cpp
    )
    target_link_libraries(Z2A_Logistics_PersistenceTests PRIVATE Qt6::Core)
    add_test(NAME core_regressions COMMAND Z2A_Logistics_PersistenceTests)
endif()

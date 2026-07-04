cmake_minimum_required(VERSION 3.16)
project(PractP2P)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Core Network Widgets REQUIRED)

set(SOURCES
    main.cpp
    p2pwindow.cpp
)

set(HEADERS
    p2pwindow.h
)

add_executable(PractP2P WIN32 ${SOURCES} ${HEADERS})

target_link_libraries(PractP2P Qt6::Core Qt6::Network Qt6::Widgets)
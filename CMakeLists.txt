cmake_minimum_required(VERSION 3.16)
project(MinePriceCalc VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql)

set(SOURCES
    main.cpp
    database.cpp
    mainwindow.cpp
    itemswidget.cpp
    marketpriceswidget.cpp
    equipmentwidget.cpp
    techniqueswidget.cpp
    sessionswidget.cpp
    calculatorwidget.cpp
    selllistwidget.cpp
)

set(HEADERS
    models.h
    database.h
    mainwindow.h
    itemswidget.h
    marketpriceswidget.h
    equipmentwidget.h
    techniqueswidget.h
    sessionswidget.h
    calculatorwidget.h
    selllistwidget.h
)

add_executable(minepricecalc ${SOURCES} ${HEADERS}
    migrations/migration001createtables.cpp
    migrations/migration002importitems.cpp
    migrations/migration001createtables.h
    migrations/migration002importitems.h
    resources.qrc
)

target_link_libraries(minepricecalc
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
)

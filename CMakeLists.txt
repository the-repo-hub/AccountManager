cmake_minimum_required(VERSION 3.27)
project(AccountManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        REQUIRED)
find_package(SQLite3 REQUIRED)
add_executable(AccountManager
        src/main.h
        src/main.cpp
        src/instagram.h
        src/instagram.cpp
        src/baseclasses.cpp
        src/baseclasses.h
        src/telegram.cpp
        src/telegram.h
        src/task.cpp
        src/task.h
        src/database.cpp
        src/database.h
)
target_link_libraries(AccountManager
        Qt::Core
        Qt::Gui
        Qt::Widgets
        SQLite::SQLite3
)


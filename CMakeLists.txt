cmake_minimum_required(VERSION 3.16)
project(KStardateNow VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(KStardateNow
    src/main.cpp
    resources.qrc
)

target_link_libraries(KStardateNow PRIVATE Qt6::Widgets)

install(TARGETS KStardateNow DESTINATION bin)
install(FILES kstardatenow.desktop DESTINATION share/applications)
install(FILES assets/kstardatenow.png DESTINATION share/icons/hicolor/512x512/apps)

cmake_minimum_required(VERSION 3.16)
project(CloudflareTunnelClient LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt 라이브러리 찾기
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Qt의 moc, uic, rcc 자동 실행 설정
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 실행 파일 생성
add_executable(CloudflareTunnelClient
        main.cpp
        mainWindow.cpp
        mainWindow.h
        mainWindow.cpp
        tunnelInfos.h
        tunnelInfos.cpp
)

# 필요한 Qt 라이브러리 링크
target_link_libraries(CloudflareTunnelClient PRIVATE Qt6::Widgets)

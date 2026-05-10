cmake_minimum_required(VERSION 3.16)
project(TypingGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找 Qt5（添加 Multimedia 和 Network 模块）
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Multimedia Network)
include(qt.cmake)
qt_standard_project_setup()

# 资源文件（如果有）
qt_add_resources(QRC_RESOURCES TypingGame.qrc)

set(PROJECT_SOURCES
    main.cpp
    TypingGame.cpp
    TypingGame.h
    ${QRC_RESOURCES}
    Common/GameBaseWidget.cpp
    Common/GameBaseWidget.h
    Common/ResourceManager.cpp
    Common/ResourceManager.h
    Games/SaveApple/Model/SaveAppleModel.cpp
    Games/SaveApple/Model/SaveAppleModel.h
    Games/SaveApple/Model/Apple.h
    Games/SaveApple/View/SaveAppleView.cpp
    Games/SaveApple/View/SaveAppleView.h
    Games/SaveApple/Controller/SaveAppleController.cpp
    Games/SaveApple/Controller/SaveAppleController.h
    Games/SaveApple/SettingsDialog.cpp
    Games/SaveApple/SettingsDialog.h
    Games/SaveApple/LevelResultDialog.cpp
    Games/SaveApple/LevelResultDialog.h
    Games/SpaceTypingDefender/Model/Enemy.h
    Games/SpaceTypingDefender/Model/GameState.h
    Games/SpaceTypingDefender/Model/Bullet.h
    Games/SpaceTypingDefender/Model/ExplosionEffect.h
    Games/SpaceTypingDefender/Model/BonusWord.h
    Games/SpaceTypingDefender/Model/AiWordProvider.cpp
    Games/SpaceTypingDefender/Model/AiWordProvider.h
    Games/SpaceTypingDefender/Model/SpaceModel.cpp
    Games/SpaceTypingDefender/Model/SpaceModel.h
    Games/SpaceTypingDefender/View/SpaceView.cpp
    Games/SpaceTypingDefender/View/SpaceView.h
    Games/SpaceTypingDefender/Controller/SpaceController.cpp
    Games/SpaceTypingDefender/Controller/SpaceController.h
    Games/SpaceTypingDefender/SpaceSettingsDialog.cpp
    Games/SpaceTypingDefender/SpaceSettingsDialog.h
)

qt_add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# set_target_properties(${PROJECT_NAME}
 #   PROPERTIES
#        WIN32_EXECUTABLE TRUE
# )

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::Multimedia   # 新增：音效支持
        Qt5::Network      # 新增：网络支持（用于单词API）
)

# 控制台测试可执行程序
add_executable(TypingGameConsole console_test_main.cpp 
              Games/SaveApple/Model/SaveAppleModel.cpp)
target_link_libraries(TypingGameConsole Qt5::Core)
target_include_directories(TypingGameConsole PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# 单元测试
enable_testing()
find_package(GTest QUIET)
if(GTest_FOUND)
    add_subdirectory(tests)
endif()
find_package(Qt5 REQUIRED COMPONENTS Core Test)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(TEST_SOURCES
    test_save_apple_model.cpp
)

add_executable(saveapple_tests ${TEST_SOURCES})
target_link_libraries(saveapple_tests PRIVATE
    Qt5::Core
    Qt5::Test
    GTest::GTest
    GTest::Main
)

target_sources(saveapple_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src/Games/SaveApple/Model/SaveAppleModel.cpp
    ${CMAKE_SOURCE_DIR}/src/Games/SaveApple/Model/SaveAppleModel.h
    ${CMAKE_SOURCE_DIR}/src/Games/SaveApple/Model/Apple.h
)

target_include_directories(saveapple_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_compile_definitions(saveapple_tests PRIVATE TESTING)

add_test(NAME SaveAppleModelTest COMMAND saveapple_tests)

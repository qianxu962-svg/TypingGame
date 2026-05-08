cmake_minimum_required(VERSION 3.16)
project(TypingGame LANGUAGES CXX)

# 设置三方库路径（写死，不入库）
set(CMAKE_PREFIX_PATH "D:/thirdparty_install/vcpkg/installed/x64-windows")

# 添加源代码子目录
add_subdirectory(src)
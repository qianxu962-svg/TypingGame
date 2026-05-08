cmake_minimum_required(VERSION 3.10)
project(KDevelopTrain)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加你的作业子项目
add_subdirectory(LessonCode/week02/homework)

# 以下为其他已存在的子目录，如果有需要可以取消注释，但请确保目录存在
# add_subdirectory(ClassExamProject)
# add_subdirectory(Example)
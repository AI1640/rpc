# 设置cmake最低版本和项目名称
cmake_minimum_required(VERSION 3.0)
project(mrprc)

set(CMAKE_BUILD_TYPE "Debug")

# 设置可执行文件输出路径
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 这是项目库文件输出路径
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)

# 设置项目编译头文件搜索路径
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/example)
# 设置库文件搜锁路径
link_directories(${PROJECT_SOURCE_DIR}/lib)

add_subdirectory(src)
# 业务代码
add_subdirectory(example)
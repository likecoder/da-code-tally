cmake_minimum_required(VERSION 3.10)

# 项目名称
project(code-tally)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 查找OpenSSL库
find_package(OpenSSL REQUIRED)

# 添加可执行文件
add_executable(code-tally main.cpp CodeLineCounter.cpp)

# 链接OpenSSL库
target_link_libraries(code-tally OpenSSL::SSL OpenSSL::Crypto)

# 包含头文件目录
target_include_directories(code-tally PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# 设置编译选项
if(MSVC)
    # MSVC编译选项
    target_compile_options(code-tally PRIVATE /W4 /WX)
else()
    # GCC或Clang编译选项
    target_compile_options(code-tally PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

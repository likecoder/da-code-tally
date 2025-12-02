cmake_minimum_required(VERSION 3.16)
project(code-tally LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 启用警告
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# 查找源文件
file(GLOB_RECURSE SOURCES 
    "src/*.cpp"
    "src/*.hpp"
)

# 创建可执行文件
add_executable(code-tally ${SOURCES})

# 链接线程库
if(WIN32)
    target_link_libraries(code-tally PRIVATE ws2_32 bcrypt)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(code-tally PRIVATE Threads::Threads)
endif()

# 设置输出目录
set_target_properties(code-tally PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

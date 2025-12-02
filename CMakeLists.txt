cmake_minimum_required(VERSION 3.20)
project(code-tally)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

# 查找线程库
find_package(Threads REQUIRED)

# 包含头文件目录
include_directories(include)

# 源文件
set(SOURCES
    src/main.cpp
    src/code_parser.cpp
    src/language_parsers.cpp
    src/directory_scanner.cpp
    src/thread_pool.cpp
    src/hash_util.cpp
    src/report_printer.cpp
)

# 头文件
set(HEADERS
    include/code_parser.h
    include/language_parsers.h
    include/directory_scanner.h
    include/thread_pool.h
    include/hash_util.h
    include/report_printer.h
    include/common.h
)

add_executable(code-tally ${SOURCES} ${HEADERS})

target_link_libraries(code-tally PRIVATE Threads::Threads)

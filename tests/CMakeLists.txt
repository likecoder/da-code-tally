cmake_minimum_required(VERSION 3.10)

# 添加测试目标
add_executable(test_code_tally
    test_language_parser.cpp
    test_directory_scanner.cpp
    test_thread_pool.cpp
    test_file_hash.cpp
    test_stats_manager.cpp
    test_main.cpp
)

# 添加包含目录
target_include_directories(test_code_tally PRIVATE ../src)

# 链接线程库
target_link_libraries(test_code_tally PRIVATE Threads::Threads)

# 设置编译选项
if(MSVC)
    target_compile_options(test_code_tally PRIVATE /W4)
else()
    target_compile_options(test_code_tally PRIVATE -Wall -Wextra -pedantic)
endif()

# 添加测试目标
add_test(NAME test_code_tally COMMAND test_code_tally)

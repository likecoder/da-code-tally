# Code Tally - 多语言代码行数统计工具

一个高效的多语言代码行数统计工具，采用有限状态机模型精准识别代码结构，支持多线程并发扫描大规模代码库。

## 特性

1. **精准的有限状态机解析引擎**
   - 逐字符分析文件内容
   - 正确区分普通代码、字符串常量、单行注释和多行注释
   - 避免将字符串内部的特殊符号误判为注释标记

2. **多语言支持**
   - C++/Java/C# 风格（// 和 /* */ 注释）
   - Python/Ruby 风格（# 单行注释和多行字符串）
   - Shell/Bash 风格（# 单行注释）

3. **智能文件过滤**
   - 自动跳过版本控制目录（.git, .svn 等）
   - 排除二进制文件和构建输出目录
   - 支持自定义过滤规则

4. **多线程并发处理**
   - 基于线程池的异步任务系统
   - 充分利用多核CPU提升扫描速度
   - 适合大规模代码库快速分析

5. **文件去重功能**
   - 使用SHA1哈希识别重复文件
   - 避免重复统计备份文件和复制粘贴的代码
   - 降低统计结果虚高问题

6. **美观的统计报告**
   - 对齐的表格形式输出
   - 显示每种语言的文件数、代码行、注释行、空行
   - 提供总计数据和注释比例

## 编译要求

- C++20 兼容编译器
- CMake 3.20 或更高版本
- 支持C++17 Filesystem库

## 编译步骤

```bash
# 创建构建目录
mkdir build
cd build

# 配置CMake
cmake ..

# 编译项目
cmake --build . --config Release
```

## 使用方法

```bash
# 扫描当前目录
./code-tally

# 扫描指定目录
./code-tally /path/to/your/project

# 指定线程数
./code-tally --jobs 8 /path/to/your/project

# 显示帮助信息
./code-tally --help
```

## 输出示例

```
Starting code-tally...
Scanning directory: ./
Using 8 threads
Duplicate file detection enabled

Found 156 source code files
Unique files after de-duplication: 148 (skipped 8 duplicates)

==================== Code Tally Statistics ====================

+------------------------+------------+------------+------------+------------+
| Language               |      Files |       Code |   Comments |     Blanks |
+------------------------+------------+------------+------------+------------+
| C++/Java/C#            |         89 |      15623 |       3256 |       2145 |
| Python/Ruby            |         45 |       8256 |       1892 |       1023 |
| Shell/Bash             |         14 |        987 |        256 |        189 |
+------------------------+------------+------------+------------+------------+
| Total                  |        148 |      24866 |       5404 |       3357 |
+------------------------+------------+------------+------------+------------+

Scan Summary:
  Total files scanned:  156
  Duplicate files skipped: 8
  Comment ratio: 21.7%

Total time taken: 1245 ms
```

## 项目结构

```
├── include/
│   ├── common.h              # 通用数据结构和常量
│   ├── code_parser.h         # 解析器抽象基类
│   ├── language_parsers.h    # 具体语言解析器
│   ├── directory_scanner.h   # 目录扫描器
│   ├── thread_pool.h         # 线程池实现
│   ├── hash_util.h           # 哈希工具类
│   └── report_printer.h      # 报告打印工具
├── src/
│   ├── common.cpp
│   ├── code_parser.cpp
│   ├── language_parsers.cpp
│   ├── directory_scanner.cpp
│   ├── thread_pool.cpp
│   ├── hash_util.cpp
│   ├── report_printer.cpp
│   └── main.cpp
├── CMakeLists.txt
└── README.md
```

## 扩展新语言

要添加对新语言的支持，只需：

1. 创建新的解析器类继承自CodeParser
2. 实现parse_line方法和get_language_name方法
3. 在CodeParser::create_parser_for_extension中添加扩展名映射

## 许可证

MIT License

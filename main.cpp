#include "CodeLineCounter.h"
#include <iostream>
#include <string>
#include <vector>

// 打印帮助信息
void printHelp() {
    std::cout << "Usage: code-tally [options] <root-directory>" << std::endl;
    std::cout << std::endl;
    std::cout << "Options: " << std::endl;
    std::cout << "  -h, --help                 Show this help message" << std::endl;
    std::cout << "  -e, --extension <ext>     Add file extension to scan (can be used multiple times)" << std::endl;
    std::cout << "  -x, --exclude <dir>       Add directory to exclude (can be used multiple times)" << std::endl;
    std::cout << "  -t, --threads <num>       Set number of threads to use (default: number of CPU cores)" << std::endl;
    std::cout << std::endl;
    std::cout << "Examples: " << std::endl;
    std::cout << "  code-tally .               Scan current directory with default settings" << std::endl;
    std::cout << "  code-tally -e cpp -e h /path/to/project  Scan only C++ files" << std::endl;
    std::cout << "  code-tally -x node_modules -x dist /path/to/project  Exclude specified directories" << std::endl;
    std::cout << "  code-tally -t 8 /path/to/project  Use 8 threads for scanning" << std::endl;
}

int main(int argc, char* argv[]) {
    CodeLineCounter counter;
    std::string rootDirectory;
    std::vector<std::string> extensions;
    std::vector<std::string> excludeDirectories;
    int threadCount = 0;

    // 解析命令行参数
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "-h" || arg == "--help") {
            printHelp();
            return 0;
        } else if (arg == "-e" || arg == "--extension") {
            if (i + 1 < argc) {
                extensions.push_back(argv[++i]);
            } else {
                std::cerr << "Error: -e/--extension option requires an argument" << std::endl;
                printHelp();
                return 1;
            }
        } else if (arg == "-x" || arg == "--exclude") {
            if (i + 1 < argc) {
                excludeDirectories.push_back(argv[++i]);
            } else {
                std::cerr << "Error: -x/--exclude option requires an argument" << std::endl;
                printHelp();
                return 1;
            }
        } else if (arg == "-t" || arg == "--threads") {
            if (i + 1 < argc) {
                threadCount = std::stoi(argv[++i]);
                if (threadCount <= 0) {
                    std::cerr << "Error: Thread count must be greater than 0" << std::endl;
                    printHelp();
                    return 1;
                }
            } else {
                std::cerr << "Error: -t/--threads option requires an argument" << std::endl;
                printHelp();
                return 1;
            }
        } else if (rootDirectory.empty()) {
            rootDirectory = arg;
        } else {
            std::cerr << "Error: Unexpected argument: " << arg << std::endl;
            printHelp();
            return 1;
        }
    }

    // 检查是否提供了根目录
    if (rootDirectory.empty()) {
        std::cerr << "Error: Root directory not specified" << std::endl;
        printHelp();
        return 1;
    }

    // 配置代码行数统计工具
    counter.setRootDirectory(rootDirectory);

    for (const auto& ext : extensions) {
        counter.addIncludeExtension(ext);
    }

    for (const auto& dir : excludeDirectories) {
        counter.addExcludeDirectory(dir);
    }

    if (threadCount > 0) {
        counter.setThreadCount(threadCount);
    }

    // 启动扫描和统计
    if (counter.start()) {
        // 打印统计报告
        counter.printReport();
        return 0;
    } else {
        return 1;
    }
}

#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <cstdlib>
#include <stdexcept>
#include <cstring>
#include <algorithm>
#include <cctype>

#include "parser.h"
#include "cpp_style_parser.h"
#include "python_style_parser.h"
#include "directory_scanner.h"
#include "thread_pool.h"
#include "file_hash.h"
#include "stats_manager.h"

using namespace code_tally;

struct Options {
    std::vector<std::string> paths;
    size_t threads = std::thread::hardware_concurrency() / 2;
    bool debug = false;
    bool help = false;
};

void print_usage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [options] <path>...\n";
    std::cout << "\n";
    std::cout << "Options:\n";
    std::cout << "  -h, --help          Show this help message and exit\n";
    std::cout << "  -j, --threads NUM   Number of threads to use (default: CPU cores / 2)\n";
    std::cout << "  -v, --debug         Enable debug output\n";
    std::cout << "  -V, --version       Show version information\n";
    std::cout << "\n";
    std::cout << "Examples:\n";
    std::cout << "  " << program_name << " /path/to/project\n";
    std::cout << "  " << program_name << " -j 8 /path/to/project /path/to/another\n";
}

void print_version() {
    std::cout << "Code Tally 1.0.0\n";
    std::cout << "Efficient Multi-Language Code Line Counter\n";
}

Options parse_args(int argc, char* argv[]) {
    Options options;
    
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
            options.help = true;
            return options;
        } else if (std::strcmp(argv[i], "-V") == 0 || std::strcmp(argv[i], "--version") == 0) {
            print_version();
            std::exit(0);
        } else if (std::strcmp(argv[i], "-v") == 0 || std::strcmp(argv[i], "--debug") == 0) {
            options.debug = true;
        } else if (std::strcmp(argv[i], "-j") == 0 || std::strcmp(argv[i], "--threads") == 0) {
            if (++i >= argc) {
                std::cerr << "Error: --threads requires an argument\n";
                std::exit(1);
            }
            try {
                options.threads = std::stoi(argv[i]);
                if (options.threads == 0) {
                    std::cerr << "Error: Number of threads must be at least 1\n";
                    std::exit(1);
                }
            } catch (const std::exception&) {
                std::cerr << "Error: Invalid thread count\n";
                std::exit(1);
            }
        } else if (argv[i][0] == '-') {
            std::cerr << "Error: Unknown option '" << argv[i] << "'\n";
            print_usage(argv[0]);
            std::exit(1);
        } else {
            options.paths.push_back(argv[i]);
        }
    }
    
    if (options.paths.empty()) {
        std::cerr << "Error: No path specified\n";
        print_usage(argv[0]);
        std::exit(1);
    }
    
    return options;
}

std::unique_ptr<LanguageParser> create_parser(const std::string& file_path) {
    // 获取文件扩展名
    size_t dot_pos = file_path.find_last_of('.');
    std::string ext;
    if (dot_pos != std::string::npos) {
        ext = file_path.substr(dot_pos + 1);
        // 转换为小写
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return std::tolower(c); });
    }
    
    // 根据扩展名选择解析器
    std::string ext_with_dot = "." + ext;
    if (CppStyleParser::static_supports_extension(ext_with_dot)) {
        return std::make_unique<CppStyleParser>();
    } else if (PythonStyleParser::static_supports_extension(ext_with_dot)) {
        return std::make_unique<PythonStyleParser>();
    } else {
        return nullptr;
    }
}

int main(int argc, char* argv[]) {
    try {
        Options options = parse_args(argc, argv);
        
        if (options.help) {
            print_usage(argv[0]);
            return 0;
        }
        
        if (options.debug) {
            std::cout << "Debug mode enabled\n";
            std::cout << "Using " << options.threads << " threads\n";
        }
        
        // 初始化组件
        DirectoryScanner scanner;
        FileDeduplicator deduplicator;
        StatsManager stats_manager;
        ThreadPool pool(options.threads);
        
        // 扫描所有路径
        std::vector<std::string> files;
        for (const auto& path : options.paths) {
            auto path_files = scanner.scan_recursive(path);
            files.insert(files.end(), path_files.begin(), path_files.end());
        }
        
        if (options.debug) {
            std::cout << "Found " << files.size() << " files to process\n";
        }
        
        // 处理每个文件
        std::vector<std::future<void>> futures;
        
        for (const auto& file_path : files) {
            futures.emplace_back(pool.submit([&]() {
                try {
                    // 创建解析器
                    auto parser = create_parser(file_path);
                    if (!parser) {
                        return;
                    }
                    
                    // 计算文件哈希值进行去重
                    bool duplicate = !deduplicator.add_file(file_path);
                    
                    if (duplicate) {
                        stats_manager.record_duplicate();
                        if (options.debug) {
                            std::cout << "Skipping duplicate file: " << file_path << "\n";
                        }
                        return;
                    }
                    
                    if (options.debug) {
                        std::cout << "Processing: " << file_path << "\n";
                    }
                    
                    // 解析文件
                    LineStats line_stats = parser->parse_file(file_path);
                    
                    // 更新统计数据
                    stats_manager.update_stats(
                        parser->get_language_name(),
                        line_stats.code_lines,
                        line_stats.comment_lines,
                        line_stats.empty_lines,
                        line_stats.total_lines
                    );
                    
                    if (options.debug) {
                        std::cout << "Processed: " << file_path << 
                            " | Code: " << line_stats.code_lines << 
                            " | Comments: " << line_stats.comment_lines << 
                            " | Empty: " << line_stats.empty_lines << 
                            " | Total: " << line_stats.total_lines << "\n";
                    }
                    
                } catch (const std::exception& e) {
                    std::cerr << "Error processing file '" << file_path << "': " << e.what() << "\n";
                }
            }));
        }
        
        // 等待所有任务完成
        for (auto& future : futures) {
            future.get();
        }
        
        // 打印报告
        stats_manager.print_report();
        
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}

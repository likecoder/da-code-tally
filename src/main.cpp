#include "directory_scanner.h"
#include "code_parser.h"
#include "thread_pool.h"
#include "hash_util.h"
#include "report_printer.h"
#include <iostream>
#include <vector>
#include <unordered_map>
#include <future>
#include <chrono>
#include <algorithm>

void print_usage() {
    std::cout << "Usage: code-tally [options] <directory>" << std::endl;
    std::cout << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -h, --help         Show this help message" << std::endl;
    std::cout << "  -d, --no-duplicates  Skip duplicate files (enabled by default)" << std::endl;
    std::cout << "  -j, --jobs N       Number of threads to use (default: auto)" << std::endl;
    std::cout << std::endl;
}

int main(int argc, char* argv[]) {
    std::string target_dir = ".";
    bool skip_duplicates = true;
    size_t thread_count = std::thread::hardware_concurrency();

    // 解析命令行参数
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            print_usage();
            return 0;
        } else if (arg == "-d" || arg == "--no-duplicates") {
            skip_duplicates = true;
        } else if (arg == "-j" || arg == "--jobs") {
            if (i + 1 < argc) {
                try {
                    thread_count = std::stoull(argv[++i]);
                } catch (const std::exception& e) {
                    std::cerr << "Invalid thread count: " << argv[i] << std::endl;
                    return 1;
                }
            } else {
                std::cerr << "Missing argument for --jobs" << std::endl;
                return 1;
            }
        } else if (arg[0] == '-') {
            std::cerr << "Unknown option: " << arg << std::endl;
            print_usage();
            return 1;
        } else {
            target_dir = arg;
        }
    }

    std::cout << "Starting code-tally..." << std::endl;
    std::cout << "Scanning directory: " << target_dir << std::endl;
    std::cout << "Using " << thread_count << " threads" << std::endl;
    if (skip_duplicates) {
        std::cout << "Duplicate file detection enabled" << std::endl;
    }
    std::cout << std::endl;

    auto start_time = std::chrono::high_resolution_clock::now();

    // 1. 扫描目录
    DirectoryScanner scanner;
    std::vector<FileInfo> files = scanner.scan(target_dir);

    if (files.empty()) {
        std::cout << "No source code files found in directory: " << target_dir << std::endl;
        return 0;
    }

    std::cout << "Found " << files.size() << " source code files" << std::endl;

    // 2. 文件去重
    std::unordered_map<std::string, std::string> file_hashes;
    std::vector<FileInfo> unique_files;
    uint64_t duplicate_count = 0;

    if (skip_duplicates) {
        for (const auto& file : files) {
            std::string hash = HashUtil::calculate_file_sha1(file.file_path);
            if (hash.empty()) {
                continue;
            }

            if (file_hashes.find(hash) != file_hashes.end()) {
                duplicate_count++;
            } else {
                file_hashes[hash] = file.file_path;
                unique_files.push_back(file);
            }
        }
        std::cout << "Unique files after de-duplication: " << unique_files.size() << " (skipped " << duplicate_count << " duplicates)" << std::endl;
    } else {
        unique_files = std::move(files);
    }

    // 3. 多线程解析文件
    ThreadPool pool(thread_count);
    std::vector<std::future<std::pair<std::string, LineStats>>> futures;

    for (const auto& file : unique_files) {
        futures.emplace_back(pool.enqueue([file]() {
            auto parser = CodeParser::create_parser_for_extension(
                [&file]() {
                    size_t dot_pos = file.file_path.find_last_of('.');
                    if (dot_pos != std::string::npos) {
                        return file.file_path.substr(dot_pos + 1);
                    }
                    return std::string();
                }()
            );

            if (parser) {
                LineStats stats = parser->parse_file(file.file_path);
                return std::make_pair(file.language, stats);
            }

            return std::make_pair(std::string("Other"), LineStats{});
        }));
    }

    // 4. 汇总结果
    std::unordered_map<std::string, LineStats> language_stats;

    for (auto& future : futures) {
        auto result = future.get();
        const std::string& lang = result.first;
        const LineStats& stats = result.second;

        language_stats[lang].total_files += stats.total_files;
        language_stats[lang].code_lines += stats.code_lines;
        language_stats[lang].comment_lines += stats.comment_lines;
        language_stats[lang].blank_lines += stats.blank_lines;
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    // 5. 打印报告
    ReportPrinter::print_report(language_stats, files.size(), duplicate_count);

    std::cout << "Total time taken: " << duration.count() << " ms" << std::endl;

    return 0;
}

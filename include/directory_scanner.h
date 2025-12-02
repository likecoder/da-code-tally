#pragma once

#include "common.h"
#include <vector>
#include <string>

class DirectoryScanner {
private:
    std::vector<FileInfo> found_files;
    
    // 检查是否为需要排除的目录
    bool is_excluded_directory(const std::string& dir_name) const;
    
    // 检查是否为需要排除的文件扩展名
    bool is_excluded_extension(const std::string& extension) const;
    
    // 获取文件扩展名
    std::string get_file_extension(const std::string& file_path) const;
    
    // 根据扩展名获取语言名称
    std::string get_language_for_extension(const std::string& extension) const;
    
    // 递归扫描目录
    void scan_directory_recursive(const std::string& dir_path);
    
public:
    // 扫描指定目录
    std::vector<FileInfo> scan(const std::string& root_path);
    
    // 设置自定义排除规则
    static void set_excluded_directories(const std::vector<std::string>& dirs);
    static void set_excluded_extensions(const std::vector<std::string>& exts);
};

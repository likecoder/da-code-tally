#include "directory_scanner.h"
#include <filesystem>
#include <string>
#include <algorithm>

namespace code_tally {

namespace fs = std::filesystem;

std::vector<std::string> DirectoryScanner::scan_directory(const std::string& root_path) const {
    std::vector<std::string> result;
    
    if (!fs::exists(root_path)) {
        return result;
    }
    
    scan_recursive(root_path, result);
    return result;
}

std::vector<std::string> DirectoryScanner::scan_recursive(const std::string& root_path) const {
    std::vector<std::string> result;
    
    if (!fs::exists(root_path)) {
        return result;
    }
    
    scan_recursive(root_path, result);
    return result;
}

void DirectoryScanner::scan_recursive(const std::string& current_path, std::vector<std::string>& result) const {
    try {
        for (const auto& entry : fs::directory_iterator(current_path)) {
            const auto& path = entry.path();
            const auto& filename = path.filename().string();
            
            if (fs::is_directory(entry)) {
                // 检查是否需要排除该目录
                if (excluded_directories_.count(filename) > 0) {
                    continue;
                }
                
                // 检查是否是隐藏目录
                if (ignore_hidden_files_ && !filename.empty() && filename[0] == '.') {
                    continue;
                }
                
                // 递归扫描子目录
                scan_recursive(path.string(), result);
            } else if (fs::is_regular_file(entry)) {
                // 检查文件是否应该被包含
                if (should_include_file(filename)) {
                    result.push_back(path.string());
                }
            }
        }
    } catch (const fs::filesystem_error& e) {
        // 跳过无法访问的目录
        return;
    }
}

bool DirectoryScanner::should_include_file(const std::string& file_name) const {
    // 检查是否是隐藏文件
    if (ignore_hidden_files_ && !file_name.empty() && file_name[0] == '.') {
        return false;
    }
    
    // 获取文件扩展名
    std::string extension = get_file_extension(file_name);
    
    // 检查是否在排除的扩展名列表中
    if (excluded_extensions_.count(extension) > 0) {
        return false;
    }
    
    // 如果设置了包含列表，检查是否在包含列表中
    if (!included_extensions_.empty()) {
        return included_extensions_.count(extension) > 0;
    }
    
    // 默认包含所有未被排除的文件
    return true;
}

std::string DirectoryScanner::get_file_extension(const std::string& file_path) noexcept {
    size_t dot_pos = file_path.find_last_of('.');
    if (dot_pos == std::string::npos) {
        return "";
    }
    
    std::string extension = file_path.substr(dot_pos);
    
    // 转换为小写
    std::transform(extension.begin(), extension.end(), extension.begin(), 
                   [](unsigned char c) { return std::tolower(c); });
    
    return extension;
}

void DirectoryScanner::add_excluded_directory(const std::string& dir_name) {
    excluded_directories_.insert(dir_name);
}

void DirectoryScanner::add_excluded_extension(const std::string& extension) {
    std::string ext = extension;
    std::transform(ext.begin(), ext.end(), ext.begin(), 
                   [](unsigned char c) { return std::tolower(c); });
    excluded_extensions_.insert(ext);
}

void DirectoryScanner::add_included_extension(const std::string& extension) {
    std::string ext = extension;
    std::transform(ext.begin(), ext.end(), ext.begin(), 
                   [](unsigned char c) { return std::tolower(c); });
    included_extensions_.insert(ext);
}

void DirectoryScanner::set_ignore_hidden_files(bool ignore) {
    ignore_hidden_files_ = ignore;
}

} // namespace code_tally

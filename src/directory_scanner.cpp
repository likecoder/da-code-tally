#include "directory_scanner.h"
#include "common.h"
#include <filesystem>
#include <algorithm>
#include <cctype>

namespace fs = std::filesystem;

bool DirectoryScanner::is_excluded_directory(const std::string& dir_name) const {
    std::string dir_lower = dir_name;
    std::transform(dir_lower.begin(), dir_lower.end(), dir_lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    for (const auto& excluded : EXCLUDED_DIRECTORIES) {
        // 支持通配符匹配
        if (excluded.find('*') != std::string::npos) {
            std::string pattern = excluded;
            size_t wildcard_pos = pattern.find('*');
            std::string prefix = pattern.substr(0, wildcard_pos);
            
            if (dir_lower.substr(0, prefix.size()) == prefix) {
                return true;
            }
        } else if (dir_lower == excluded) {
            return true;
        }
    }
    
    return false;
}

bool DirectoryScanner::is_excluded_extension(const std::string& extension) const {
    std::string ext_lower = extension;
    std::transform(ext_lower.begin(), ext_lower.end(), ext_lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    return std::find(EXCLUDED_EXTENSIONS.begin(), EXCLUDED_EXTENSIONS.end(), ext_lower) != EXCLUDED_EXTENSIONS.end();
}

std::string DirectoryScanner::get_file_extension(const std::string& file_path) const {
    fs::path path(file_path);
    if (path.has_extension()) {
        std::string ext = path.extension().string();
        if (!ext.empty() && ext[0] == '.') {
            ext = ext.substr(1);
        }
        return ext;
    }
    return "";
}

std::string DirectoryScanner::get_language_for_extension(const std::string& extension) const {
    std::string ext_lower = extension;
    std::transform(ext_lower.begin(), ext_lower.end(), ext_lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    for (const auto& [language, extensions] : LANGUAGE_EXTENSIONS) {
        if (std::find(extensions.begin(), extensions.end(), ext_lower) != extensions.end()) {
            return language;
        }
    }
    
    return "Other";
}

void DirectoryScanner::scan_directory_recursive(const std::string& dir_path) {
    try {
        for (const auto& entry : fs::directory_iterator(dir_path)) {
            try {
                if (entry.is_directory()) {
                    std::string dir_name = entry.path().filename().string();
                    if (!is_excluded_directory(dir_name)) {
                        scan_directory_recursive(entry.path().string());
                    }
                } else if (entry.is_regular_file()) {
                    std::string file_path = entry.path().string();
                    std::string extension = get_file_extension(file_path);
                    
                    if (!extension.empty() && !is_excluded_extension(extension)) {
                        std::string language = get_language_for_extension(extension);
                        found_files.push_back({file_path, language});
                    }
                }
            } catch (const fs::filesystem_error& e) {
                // 忽略权限不足或其他无法访问的文件
                continue;
            }
        }
    } catch (const fs::filesystem_error& e) {
        // 忽略无法访问的目录
        return;
    }
}

std::vector<FileInfo> DirectoryScanner::scan(const std::string& root_path) {
    found_files.clear();
    
    if (fs::exists(root_path) && fs::is_directory(root_path)) {
        scan_directory_recursive(root_path);
    }
    
    return found_files;
}

void DirectoryScanner::set_excluded_directories(const std::vector<std::string>& dirs) {
    // 可以扩展实现自定义排除目录
}

void DirectoryScanner::set_excluded_extensions(const std::vector<std::string>& exts) {
    // 可以扩展实现自定义排除扩展名
}

#ifndef CODE_TALLY_DIRECTORY_SCANNER_H
#define CODE_TALLY_DIRECTORY_SCANNER_H

#include <string>
#include <vector>
#include <unordered_set>

namespace code_tally {

class DirectoryScanner {
public:
    DirectoryScanner() = default;
    
    // 递归扫描目录，返回符合条件的文件路径列表
    std::vector<std::string> scan_directory(const std::string& root_path) const;
    
    // 递归扫描目录，返回符合条件的文件路径列表（重载版本）
    std::vector<std::string> scan_recursive(const std::string& root_path) const;
    
    // 添加要排除的目录
    void add_excluded_directory(const std::string& dir_name);
    
    // 添加要排除的文件扩展名
    void add_excluded_extension(const std::string& extension);
    
    // 添加要包含的文件扩展名（如果设置了包含列表，则只包含这些扩展名）
    void add_included_extension(const std::string& extension);
    
    // 设置是否忽略隐藏文件（默认true）
    void set_ignore_hidden_files(bool ignore);
    
private:
    std::unordered_set<std::string> excluded_directories_ = {
        ".git", ".svn", ".hg", ".cvs", "node_modules", "bower_components",
        "__pycache__", ".pycache", "build", "dist", "out", "bin", "obj",
        "target", ".vs", ".idea", ".vscode", "gradle", ".m2", "vendor"
    };
    
    std::unordered_set<std::string> excluded_extensions_ = {
        ".exe", ".dll", ".so", ".dylib", ".o", ".obj", ".a", ".lib",
        ".class", ".jar", ".war", ".ear", ".zip", ".tar", ".gz", ".bz2",
        ".xz", ".7z", ".rar", ".iso", ".img", ".pdf", ".doc", ".docx",
        ".xls", ".xlsx", ".ppt", ".pptx", ".odt", ".ods", ".odp",
        ".jpg", ".jpeg", ".png", ".gif", ".bmp", ".tiff", ".svg",
        ".mp3", ".mp4", ".avi", ".mov", ".wmv", ".flv", ".webm",
        ".swf", ".ttf", ".otf", ".woff", ".woff2", ".eot",
        ".ico", ".cur", ".dat", ".log", ".tmp", ".temp", ".bak",
        ".backup", ".old", ".db"
    };
    
    std::unordered_set<std::string> included_extensions_;
    bool ignore_hidden_files_ = true;
    
    // 递归扫描目录的辅助函数
    void scan_recursive(const std::string& current_path, std::vector<std::string>& result) const;
    
    // 检查文件是否应该被包含
    bool should_include_file(const std::string& file_name) const;
    
    // 获取文件扩展名
    static std::string get_file_extension(const std::string& file_path) noexcept;
};

} // namespace code_tally

#endif // CODE_TALLY_DIRECTORY_SCANNER_H
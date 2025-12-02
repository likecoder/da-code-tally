#include "common.h"

// 语言扩展名映射表
const std::unordered_map<std::string, std::vector<std::string>> LANGUAGE_EXTENSIONS = {
    {"C++/Java/C#", {"cpp", "cxx", "cc", "c", "java", "cs", "h", "hpp", "hxx"}},
    {"Python/Ruby", {"py", "rb", "pyc"}},
    {"Shell/Bash", {"sh", "bash", "zsh", "fish"}}
};

// 需要排除的目录
const std::vector<std::string> EXCLUDED_DIRECTORIES = {
    ".git", ".svn", ".hg", ".bzr",
    "node_modules", "dist", "build", "target",
    "out", "bin", "obj", "cmake-build-*",
    "venv", "__pycache__", ".idea", ".vscode"
};

// 需要排除的二进制文件扩展名
const std::vector<std::string> EXCLUDED_EXTENSIONS = {
    "exe", "dll", "so", "o", "a", "lib", "obj",
    "png", "jpg", "jpeg", "gif", "bmp", "svg",
    "pdf", "doc", "docx", "xls", "xlsx", "ppt", "pptx",
    "zip", "rar", "7z", "tar", "gz", "bz2",
    "class", "jar", "war", "ear"
};

#include "CodeLineCounter.h"
#include <iostream>
#include <iomanip>
#include <unordered_set>
#include <unordered_map>
#include <fstream>
#include <iterator>
#include <algorithm>
#include <cctype>
#include <iterator>
#include <stdexcept>

// 定义常用的文件扩展名与解析器类型的映射
const std::unordered_map<std::string, std::string> extensionToParserMap = {
    // C风格注释语言
    {".cpp", "cstyle"},
    {".cc", "cstyle"},
    {".cxx", "cstyle"},
    {".c", "cstyle"},
    {".h", "cstyle"},
    {".hpp", "cstyle"},
    {".java", "cstyle"},
    {".cs", "cstyle"},
    {".js", "cstyle"},
    {".ts", "cstyle"},
    {".php", "cstyle"},
    {
    ".swift", "cstyle"},
    // Python风格注释语言
    {".py", "pythonstyle"},
    {".sh", "pythonstyle"},
    {".bash", "pythonstyle"},
    {".zsh", "pythonstyle"},
    {".ksh", "pythonstyle"}
};

// 定义常见的要排除的目录
const std::vector<std::string> defaultExcludeDirectories = {
    ".git",
    ".svn",
    ".hg",
    ".bzr",
    "node_modules",
    "dist",
    "build",
    "target",
    "out",
    "bin",
    "obj",
    ".idea",
    ".vscode",
    "__pycache__",
    ".DS_Store"
};

// 定义常见的二进制文件扩展名
const std::unordered_set<std::string> binaryFileExtensions = {
    ".exe",
    ".dll",
    ".so",
    ".dylib",
    ".bin",
    ".obj",
    ".o",
    ".lib",
    ".a",
    ".jar",
    ".war",
    ".ear",
    ".zip",
    ".rar",
    ".7z",
    ".tar",
    ".gz",
    ".bz2",
    ".xz",
    ".pdf",
    ".doc",
    ".docx",
    ".xls",
    ".xlsx",
    ".ppt",
    ".pptx",
    ".jpg",
    ".jpeg",
    ".png",
    ".gif",
    ".bmp",
    ".tiff",
    ".ico",
    ".mp3",
    ".mp4",
    ".avi",
    ".mkv",
    ".flv",
    ".swf"
};

// CodeLineCounter构造函数
CodeLineCounter::CodeLineCounter() 
    : threadPoolSize_(std::thread::hardware_concurrency()),
      stopThreads_(false) {
    
    // 初始化默认的排除目录
    for (const auto& dir : defaultExcludeDirectories) {
        excludeDirectories_.insert(dir);
    }

    // 初始化解析器
    parsers_.emplace("cstyle", std::make_unique<CStyleParser>());
    parsers_.emplace("pythonstyle", std::make_unique<PythonStyleParser>());
}

// CodeLineCounter析构函数
CodeLineCounter::~CodeLineCounter() {
    // 停止所有工作线程
    stopThreads_ = true;
    condition_.notify_all();

    for (auto& thread : workerThreads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
}

// 设置要扫描的根目录
void CodeLineCounter::setRootDirectory(const std::string& rootDir) {
    rootDirectory_ = rootDir;
}

// 添加要排除的目录
void CodeLineCounter::addExcludeDirectory(const std::string& excludeDir) {
    excludeDirectories_.insert(excludeDir);
}

// 添加要扫描的文件扩展名
void CodeLineCounter::addFileExtension(const std::string& ext) {
    std::string lowerExt = ext;
    std::transform(lowerExt.begin(), lowerExt.end(), lowerExt.begin(), ::tolower);

    if (lowerExt.empty()) {
        return;
    }

    if (lowerExt[0] != '.') {
        lowerExt = "." + lowerExt;
    }

    includeExtensions_.insert(lowerExt);
}

// 设置线程池大小
void CodeLineCounter::setThreadPoolSize(int poolSize) {
    if (poolSize > 0) {
        threadPoolSize_ = poolSize;
    }
}

// 开始扫描和统计
bool CodeLineCounter::start() {
    if (rootDirectory_.empty()) {
        std::cerr << "Error: Root directory not set." << std::endl;
        return false;
    }

    if (!std::filesystem::exists(rootDirectory_) || !std::filesystem::is_directory(rootDirectory_)) {
        std::cerr << "Error: Root directory does not exist or is not a directory." << std::endl;
        return false;
    }

    // 扫描目录，收集所有要处理的文件
    std::cout << "Scanning directory: " << rootDirectory_ << std::endl;
    scanDirectory(rootDirectory_);

    if (taskQueue_.empty()) {
        std::cout << "No files found to process." << std::endl;
        return true;
    }

    std::cout << "Found " << taskQueue_.size() << " files to process." << std::endl;

    // 初始化线程池
    for (int i = 0; i < threadPoolSize_; ++i) {
        workerThreads_.emplace_back(&CodeLineCounter::workerThread, this);
    }

    // 等待所有任务完成
    while (true) {
        std::unique_lock<std::mutex> lock(queueMutex_);
        if (taskQueue_.empty()) {
            break;
        }
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // 停止线程池
    stopThreads_ = true;
    condition_.notify_all();

    for (auto& thread : workerThreads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }

    workerThreads_.clear();

    std::cout << "Processing complete." << std::endl;

    return true;
}

// 获取统计结果
const std::unordered_map<std::string, LineStats>& CodeLineCounter::getLanguageStats() const {
    return languageStats_;
}

// 获取总统计结果
LineStats CodeLineCounter::getTotalStats() const {
    LineStats total;

    for (const auto& pair : languageStats_) {
        total = total + pair.second;
    }

    return total;
}

// 打印统计报告
void CodeLineCounter::printReport() const {
    std::cout << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << "          Code Line Count Report         " << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << std::endl;

    // 表格头部
    std::cout << std::left << std::setw(15) << "Language" 
              << std::right << std::setw(10) << "Files" 
              << std::right << std::setw(15) << "Code Lines" 
              << std::right << std::setw(15) << "Comment Lines" 
              << std::right << std::setw(15) << "Blank Lines" 
              << std::right << std::setw(15) << "Total Lines" 
              << std::endl;

    std::cout << std::string(100, '-') << std::endl;

    // 表格内容
    for (const auto& pair : languageStats_) {
        const std::string& language = pair.first;
        const LineStats& stats = pair.second;

        std::cout << std::left << std::setw(15) << language 
                  << std::right << std::setw(10) << languageFileCount_.at(language) 
                  << std::right << std::setw(15) << stats.codeLines 
                  << std::right << std::setw(15) << stats.commentLines 
                  << std::right << std::setw(15) << stats.blankLines 
                  << std::right << std::setw(15) << stats.totalLines 
                  << std::endl;
    }

    std::cout << std::string(100, '-') << std::endl;

    // 总计行
    LineStats total = getTotalStats();
    int totalFiles = 0;

    for (const auto& pair : languageFileCount_) {
        totalFiles += pair.second;
    }

    std::cout << std::left << std::setw(15) << "Total" 
              << std::right << std::setw(10) << totalFiles 
              << std::right << std::setw(15) << total.codeLines 
              << std::right << std::setw(15) << total.commentLines 
              << std::right << std::setw(15) << total.blankLines 
              << std::right << std::setw(15) << total.totalLines 
              << std::endl;

    std::cout << std::endl;
    std::cout << "==========================================" << std::endl;
}

// 递归扫描目录
void CodeLineCounter::scanDirectory(const std::filesystem::path& dirPath) {
    try {
        if (std::filesystem::is_directory(dirPath)) {
            // 检查是否应该排除该目录
            if (shouldExcludeDirectory(dirPath)) {
                return;
            }

            // 遍历目录中的所有条目
            for (const auto& entry : std::filesystem::directory_iterator(dirPath)) {
                if (std::filesystem::is_directory(entry.path())) {
                    // 递归扫描子目录
                    scanDirectory(entry.path());
                } else if (std::filesystem::is_regular_file(entry.path())) {
                    // 检查是否应该扫描该文件
                    if (shouldScanFile(entry.path())) {
                        // 计算文件哈希值
                        std::string hashValue = calculateFileHash(entry.path());

                        // 检查文件是否已经处理过（去重）
                        std::unique_lock<std::mutex> hashLock(hashMutex_);
                        if (processedFiles_.find(hashValue) != processedFiles_.end()) {
                            // 文件已经处理过，跳过
                            hashLock.unlock();
                            continue;
                        }

                        // 将文件哈希值标记为已处理
                        processedFiles_[hashValue] = true;
                        hashLock.unlock();

                        // 获取文件扩展名
                        std::string fileExt = entry.path().extension().string();
                        std::transform(fileExt.begin(), fileExt.end(), fileExt.begin(), ::tolower);

                        // 将文件添加到任务队列
                        std::unique_lock<std::mutex> queueLock(queueMutex_);
                        taskQueue_.emplace(entry.path().string(), fileExt);
                        queueLock.unlock();
                    }
                }
            }
        }
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Error scanning directory: " << e.what() << std::endl;
    }
}

// 检查文件是否应该被扫描
bool CodeLineCounter::shouldScanFile(const std::filesystem::path& filePath) const {
    // 检查文件扩展名是否在扫描列表中
    std::string fileExt = filePath.extension().string();
    std::transform(fileExt.begin(), fileExt.end(), fileExt.begin(), ::tolower);

    // 如果文件扩展名带有一个点，将其移除
    if (!fileExt.empty() && fileExt[0] == '.') {
        fileExt = fileExt.substr(1);
    }

    if (!includeExtensions_.empty()) {
        // 检查用户指定的文件扩展名是否与文件的扩展名匹配
        bool found = false;
        for (const auto& ext : includeExtensions_) {
            std::string userExt = ext;
            std::transform(userExt.begin(), userExt.end(), userExt.begin(), ::tolower);

            // 如果用户指定的文件扩展名带有一个点，将其移除
            if (!userExt.empty() && userExt[0] == '.') {
                userExt = userExt.substr(1);
            }

            // 如果用户指定的文件扩展名与文件的扩展名匹配，或者用户指定的是"*"，则匹配
            if (userExt == fileExt || userExt == "*") {
                found = true;
                break;
            }
        }

        if (!found) {
            // 文件扩展名不在扫描列表中，跳过
            return false;
        }
    }

    // 检查文件是否是二进制文件
    if (binaryFileExtensions.find(fileExt) != binaryFileExtensions.end()) {
        // 是二进制文件，跳过
        return false;
    }

    // 检查文件是否太大（超过100MB）
    const std::uintmax_t maxFileSize = 100 * 1024 * 1024; // 100MB
    if (std::filesystem::file_size(filePath) > maxFileSize) {
        // 文件太大，跳过
        return false;
    }

    return true;
}

// 检查目录是否应该被排除
bool CodeLineCounter::shouldExcludeDirectory(const std::filesystem::path& dirPath) const {
    std::string dirName = dirPath.filename().string();

    // 检查目录是否在排除列表中
    if (std::find(excludeDirectories_.begin(), excludeDirectories_.end(), dirName) != excludeDirectories_.end()) {
        return true;
    }

    // 检查目录是否是隐藏目录（以.开头）
    if (!dirName.empty() && dirName[0] == '.') {
        return true;
    }

    return false;
}

// 计算文件的简单哈希值（用于去重）
std::string CodeLineCounter::calculateFileHash(const std::filesystem::path& filePath) const {
    try {
        std::ifstream file(filePath, std::ios::binary);
        if (!file.is_open()) {
            return "";
        }

        // 使用简单的哈希算法（将文件内容的所有字节相加并乘以31）
        unsigned long long hashValue = 0;
        constexpr size_t BUFFER_SIZE = 8192;
        unsigned char buffer[BUFFER_SIZE];

        while (file.read(reinterpret_cast<char*>(buffer), BUFFER_SIZE)) {
            for (size_t i = 0; i < BUFFER_SIZE; ++i) {
                hashValue = hashValue * 31 + buffer[i];
            }
        }

        // 处理剩余的字节
        size_t remaining = file.gcount();
        if (remaining > 0) {
            for (size_t i = 0; i < remaining; ++i) {
                hashValue = hashValue * 31 + buffer[i];
            }
        }

        file.close();

        // 将哈希值转换为十六进制字符串
        std::ostringstream oss;
        oss << std::hex << std::setfill('0') << std::setw(16) << hashValue;

        return oss.str();
    } catch (const std::exception& e) {
        std::cerr << "Error calculating file hash: " << e.what() << std::endl;
        return "";
    }
}

// 处理单个文件的统计任务
LineStats CodeLineCounter::processFile(const FileInfo& fileInfo) {
    // 根据文件扩展名选择合适的解析器
    std::string parserType = "cstyle"; // 默认使用C风格解析器

    std::filesystem::path filePath(fileInfo.filePath);
    std::string fileExt = filePath.extension().string();
    std::transform(fileExt.begin(), fileExt.end(), fileExt.begin(), ::tolower);

    auto it = extensionToParserMap.find(fileExt);
    if (it != extensionToParserMap.end()) {
        parserType = it->second;
    }

    // 获取解析器
    auto parserIt = parsers_.find(parserType);
    if (parserIt == parsers_.end()) {
        std::cerr << "Error: No parser found for type " << parserType << std::endl;
        return LineStats();
    }

    // 重置解析器状态
    parserIt->second->reset();

    // 解析文件
    LineStats stats = parserIt->second->parseFile(fileInfo.filePath);

    // 确定语言名称
    std::string language;
    if (fileExt == ".cpp" || fileExt == ".cc" || fileExt == ".cxx" || fileExt == ".c" || fileExt == ".h" || fileExt == ".hpp") {
        language = "C/C++";
    } else if (fileExt == ".java") {
        language = "Java";
    } else if (fileExt == ".cs") {
        language = "C#";
    } else if (fileExt == ".js") {
        language = "JavaScript";
    } else if (fileExt == ".ts") {
        language = "TypeScript";
    } else if (fileExt == ".php") {
        language = "PHP";
    } else if (fileExt == ".swift") {
        language = "Swift";
    } else if (fileExt == ".py") {
        language = "Python";
    } else if (fileExt == ".sh" || fileExt == ".bash" || fileExt == ".zsh" || fileExt == ".ksh") {
        language = "Shell";
    } else {
        language = fileExt.substr(1); // 去除点号
    }

    // 合并统计结果
    std::unique_lock<std::mutex> statsLock(resultsMutex_);
    languageStats_[language] = languageStats_[language] + stats;
    languageFileCount_[language]++;
    statsLock.unlock();

    return stats;
}

// 线程池工作函数
void CodeLineCounter::workerThread() {
    while (true) {
        std::unique_lock<std::mutex> lock(queueMutex_);

        // 等待任务或停止信号
        condition_.wait(lock, [this] { return !taskQueue_.empty() || stopThreads_; });

        // 如果收到停止信号且任务队列为空，则退出线程
        if (stopThreads_ && taskQueue_.empty()) {
            break;
        }

        // 从任务队列中获取一个任务
        FileInfo fileInfo = taskQueue_.front();
        taskQueue_.pop();

        lock.unlock();

        // 处理任务
        processFile(fileInfo);
    }
}

// 解析文件
void CodeParser::reset() {
    currentState_ = State::NORMAL;
    lineStats_ = LineStats();
}

LineStats CodeParser::parseFile(const std::string& filePath) {
    try {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            std::cerr << "Error: Failed to open file " << filePath << std::endl;
            return LineStats();
        }

        std::string line;
        while (std::getline(file, line)) {
            parseLine(line);
        }

        file.close();
    } catch (const std::exception& e) {
        std::cerr << "Error parsing file " << filePath << ": " << e.what() << std::endl;
    }

    return lineStats_;
}

// CStyleParser实现
void CStyleParser::parseLine(const std::string& line) {
    lastChar_ = '\0';

    // 检查是否是空行
    std::string trimmedLine = line;
    trimmedLine.erase(trimmedLine.begin(), std::find_if(trimmedLine.begin(), trimmedLine.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));

    if (trimmedLine.empty()) {
        lineStats_.blankLines++;
        lineStats_.totalLines++;
        return;
    }

    // 标记是否是代码行
    bool isCodeLine = false;

    for (char c : line) {
        switch (currentState_) {
            case State::NORMAL:
                handleNormalState(c);
                if (currentState_ == State::NORMAL && !std::isspace(c)) {
                    isCodeLine = true;
                }
                break;
            case State::SINGLE_QUOTE:
                handleSingleQuoteState(c);
                break;
            case State::DOUBLE_QUOTE:
                handleDoubleQuoteState(c);
                break;
            case State::SINGLE_COMMENT:
                handleSingleCommentState(c);
                break;
            case State::MULTI_COMMENT:
                handleMultiCommentState(c);
                break;
        }

        lastChar_ = c;
    }

    // 单行注释在换行时结束
    if (currentState_ == State::SINGLE_COMMENT) {
        currentState_ = State::NORMAL;
    }

    // 统计行类型
    if (isCodeLine) {
        lineStats_.codeLines++;
    } else {
        lineStats_.commentLines++;
    }

    lineStats_.totalLines++;
}

void CStyleParser::handleNormalState(char c) {
    if (lastChar_ == '/' && c == '/') {
        // 进入单行注释状态
        currentState_ = State::SINGLE_COMMENT;
    } else if (lastChar_ == '/' && c == '*') {
        // 进入多行注释状态
        currentState_ = State::MULTI_COMMENT;
    } else if (c == '\'') {
        // 进入单引号字符串状态
        currentState_ = State::SINGLE_QUOTE;
    } else if (c == '"') {
        // 进入双引号字符串状态
        currentState_ = State::DOUBLE_QUOTE;
    }
}

void CStyleParser::handleSingleQuoteState(char c) {
    if (c == '\'' && lastChar_ != '\\') {
        // 退出单引号字符串状态
        currentState_ = State::NORMAL;
    }
}

void CStyleParser::handleDoubleQuoteState(char c) {
    if (c == '"' && lastChar_ != '\\') {
        // 退出双引号字符串状态
        currentState_ = State::NORMAL;
    }
}

void CStyleParser::handleSingleCommentState(char c) {
    // 单行注释状态下，任何字符都不会改变状态，直到换行
}

void CStyleParser::handleMultiCommentState(char c) {
    if (lastChar_ == '*' && c == '/') {
        // 退出多行注释状态
        currentState_ = State::NORMAL;
    }
}

// PythonStyleParser实现
void PythonStyleParser::parseLine(const std::string& line) {
    lastChar_ = '\0';

    // 检查是否是空行
    std::string trimmedLine = line;
    trimmedLine.erase(trimmedLine.begin(), std::find_if(trimmedLine.begin(), trimmedLine.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));

    if (trimmedLine.empty()) {
        lineStats_.blankLines++;
        lineStats_.totalLines++;
        return;
    }

    // 标记是否是代码行
    bool isCodeLine = false;

    for (char c : line) {
        switch (currentState_) {
            case State::NORMAL:
                handleNormalState(c);
                if (currentState_ == State::NORMAL && !std::isspace(c)) {
                    isCodeLine = true;
                }
                break;
            case State::SINGLE_QUOTE:
                handleSingleQuoteState(c);
                break;
            case State::DOUBLE_QUOTE:
                handleDoubleQuoteState(c);
                break;
            case State::SINGLE_COMMENT:
                handleSingleCommentState(c);
                break;
            case State::MULTI_COMMENT:
                handleMultiCommentState(c);
                break;
        }

        lastChar_ = c;
    }

    // Python风格注释在换行时结束
    if (currentState_ == State::SINGLE_COMMENT) {
        currentState_ = State::NORMAL;
    }

    // 统计行类型
    if (isCodeLine) {
        lineStats_.codeLines++;
    } else {
        lineStats_.commentLines++;
    }

    lineStats_.totalLines++;
}

void PythonStyleParser::handleNormalState(char c) {
    if (c == '#') {
        // 进入单行注释状态
        currentState_ = State::SINGLE_COMMENT;
    } else if (c == '\'') {
        if (lastChar_ == '\'' && c == '\'') {
            // 进入三单引号多行注释状态
            currentState_ = State::MULTI_COMMENT;
        } else {
            // 进入单引号字符串状态
            currentState_ = State::SINGLE_QUOTE;
        }
    } else if (c == '"') {
        if (lastChar_ == '"' && c == '"') {
            // 进入三双引号多行注释状态
            currentState_ = State::MULTI_COMMENT;
        } else {
            // 进入双引号字符串状态
            currentState_ = State::DOUBLE_QUOTE;
        }
    }
}

void PythonStyleParser::handleSingleQuoteState(char c) {
    if (c == '\'' && lastChar_ != '\\') {
        // 退出单引号字符串状态
        currentState_ = State::NORMAL;
    }
}

void PythonStyleParser::handleDoubleQuoteState(char c) {
    if (c == '"' && lastChar_ != '\\') {
        // 退出双引号字符串状态
        currentState_ = State::NORMAL;
    }
}

void PythonStyleParser::handleSingleCommentState(char c) {
    // 单行注释状态下，任何字符都不会改变状态，直到换行
}

void PythonStyleParser::handleMultiCommentState(char c) {
    // Python的三引号多行注释需要检查是否有三个连续的引号
    if ((c == '\'' && lastChar_ == '\'' && previousChar_ == '\'') ||
        (c == '"' && lastChar_ == '"' && previousChar_ == '"')) {
        // 退出多行注释状态
        currentState_ = State::NORMAL;
    }
}

// 实现addIncludeExtension方法
void CodeLineCounter::addIncludeExtension(const std::string& extension) {
    // 检查扩展名是否已经存在
    if (includeExtensions_.find(extension) == includeExtensions_.end()) {
        includeExtensions_.insert(extension);
    }
}

// 实现setThreadCount方法
void CodeLineCounter::setThreadCount(int threadCount) {
    // 确保线程数不小于1
    if (threadCount > 0) {
        threadCount_ = threadCount;
    } else {
        threadCount_ = 1;
    }
}

#ifndef CODE_LINE_COUNTER_H
#define CODE_LINE_COUNTER_H

#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <unordered_set>
#include <atomic>
#include <memory>
#include <unordered_map>

// 定义统计结果结构体
struct LineStats {
    int totalLines;      // 总行数
    int codeLines;       // 代码行数
    int commentLines;    // 注释行数
    int blankLines;      // 空行数
    int mixedLines;      // 混合代码和注释的行数

    LineStats() : totalLines(0), codeLines(0), commentLines(0), blankLines(0), mixedLines(0) {}

    // 重载加法运算符，用于合并统计结果
    LineStats& operator+=(const LineStats& other) {
        totalLines += other.totalLines;
        codeLines += other.codeLines;
        commentLines += other.commentLines;
        blankLines += other.blankLines;
        mixedLines += other.mixedLines;
        return *this;
    }

    // 重载加法运算符
    LineStats operator+(const LineStats& other) const {
        LineStats result = *this;
        result += other;
        return result;
    }
};

// 定义文件信息结构体
struct FileInfo {
    std::string filePath;    // 文件路径
    std::string fileType;    // 文件类型
    LineStats stats;          // 统计结果

    // 默认构造函数
    FileInfo() = default;

    // 带参数的构造函数
    FileInfo(std::string path, std::string type, LineStats s = LineStats())
        : filePath(std::move(path)), fileType(std::move(type)), stats(s) {}
};

// 定义代码解析器基类
class CodeParser {
public:
    CodeParser() : currentState_(State::NORMAL), lineStats_() {}
    virtual ~CodeParser() = default;

    // 解析文件
    LineStats parseFile(const std::string& filePath);

    // 重置解析器状态
    void reset();

protected:
    // 定义状态枚举
    enum class State {
        NORMAL,          // 普通代码状态
        SINGLE_QUOTE,   // 单引号字符串状态
        DOUBLE_QUOTE,   // 双引号字符串状态
        SINGLE_COMMENT, // 单行注释状态
        MULTI_COMMENT   // 多行注释状态
    };

    // 解析一行代码
    virtual void parseLine(const std::string& line) = 0;

    // 处理普通代码状态
    virtual void handleNormalState(char c) = 0;

    // 处理单引号字符串状态
    virtual void handleSingleQuoteState(char c) = 0;

    // 处理双引号字符串状态
    virtual void handleDoubleQuoteState(char c) = 0;

    // 处理单行注释状态
    virtual void handleSingleCommentState(char c) = 0;

    // 处理多行注释状态
    virtual void handleMultiCommentState(char c) = 0;

protected:
    State currentState_; // 当前解析状态
    LineStats lineStats_; // 统计结果
};

// C风格注释解析器（支持C++、Java、C#等）
class CStyleParser : public CodeParser {
public:
    CStyleParser() : CodeParser(), lastChar_('\0') {}

protected:
    void parseLine(const std::string& line) override;
    void handleNormalState(char c) override;
    void handleSingleQuoteState(char c) override;
    void handleDoubleQuoteState(char c) override;
    void handleSingleCommentState(char c) override;
    void handleMultiCommentState(char c) override;

private:
    char lastChar_; // 上一个字符，用于处理转义序列
};

// Python风格注释解析器（支持Python、Shell等）
class PythonStyleParser : public CodeParser {
public:
    PythonStyleParser() : CodeParser(), lastChar_('\0'), previousChar_('\0') {}

protected:
    void parseLine(const std::string& line) override;
    void handleNormalState(char c) override;
    void handleSingleQuoteState(char c) override;
    void handleDoubleQuoteState(char c) override;
    void handleSingleCommentState(char c) override;
    void handleMultiCommentState(char c) override;

private:
    char lastChar_; // 上一个字符，用于处理转义序列
    char previousChar_; // 前一个字符，用于处理三引号注释
};

// 定义代码行数统计器类
class CodeLineCounter {
public:
    CodeLineCounter();
    ~CodeLineCounter();

    // 设置根目录
    void setRootDirectory(const std::string& rootDir);

    // 添加要包含的文件扩展名
    void addIncludeExtension(const std::string& extension);
    void addFileExtension(const std::string& ext);

    // 添加要排除的目录
    void addExcludeDirectory(const std::string& directory);

    // 设置线程数
    void setThreadCount(int threadCount);
    void setThreadPoolSize(int poolSize);

    // 开始统计
    bool start();

    // 取消统计
    void cancel();

    // 获取统计结果
    std::vector<FileInfo> getResults() const;

    // 获取总统计结果
    LineStats getTotalStats() const;

    // 获取总文件数
    int getTotalFiles() const;

    // 获取已处理文件数
    int getProcessedFiles() const;

    // 获取语言统计结果
    const std::unordered_map<std::string, LineStats>& getLanguageStats() const;

    // 打印统计报告
    void printReport() const;

private:
    // 扫描目录
    void scanDirectory(const std::filesystem::path& dirPath);

    // 处理文件
    LineStats processFile(const FileInfo& fileInfo);

    // 检查文件是否应该被扫描
    bool shouldScanFile(const std::filesystem::path& filePath) const;

    // 检查目录是否应该被排除
    bool shouldExcludeDirectory(const std::filesystem::path& dirPath) const;

    // 计算文件的简单哈希值（用于去重）
    std::string calculateFileHash(const std::filesystem::path& filePath) const;

    // 工作线程函数
    void workerThread();

private:
    std::string rootDirectory_;                          // 根目录
    std::unordered_set<std::string> includeExtensions_; // 要包含的文件扩展名
    std::unordered_set<std::string> excludeDirectories_; // 要排除的目录
    int threadCount_ = std::thread::hardware_concurrency(); // 线程数

    std::queue<std::filesystem::path> fileQueue_; // 文件队列
    mutable std::mutex queueMutex_;                 // 队列互斥锁
    std::condition_variable queueCondition_;         // 队列条件变量

    std::vector<FileInfo> results_; // 统计结果
    mutable std::mutex resultsMutex_; // 结果互斥锁
    mutable std::mutex hashMutex_; // 哈希值互斥锁
    std::queue<FileInfo> taskQueue_; // 任务队列

    LineStats totalStats_; // 总统计结果
    std::atomic<int> totalFiles_; // 总文件数
    std::unordered_map<std::string, bool> processedFiles_; // 已处理文件的哈希值

    std::atomic<bool> canceled_; // 是否取消统计
    std::unordered_set<std::string> processedHashes_; // 已处理文件的哈希值（用于去重）

    int threadPoolSize_; // 线程池大小
    std::atomic<bool> stopThreads_; // 是否停止线程
    std::vector<std::thread> workerThreads_; // 工作线程向量
    std::unordered_map<std::string, std::unique_ptr<CodeParser>> parsers_; // 解析器映射
    std::condition_variable condition_; // 线程条件变量

    std::unordered_map<std::string, int> languageFileCount_; // 每种语言的文件数
    std::unordered_map<std::string, LineStats> languageStats_; // 每种语言的统计结果
};

#endif // CODE_LINE_COUNTER_H
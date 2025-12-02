#ifndef CODE_TALLY_FILE_HASH_H
#define CODE_TALLY_FILE_HASH_H

#include <string>
#include <vector>
#include <array>
#include <cstdint>

namespace code_tally {

class FileHasher {
public:
    // SHA-1哈希值大小（20字节）
    static constexpr size_t SHA1_HASH_SIZE = 20;
    using Sha1Hash = std::array<uint8_t, SHA1_HASH_SIZE>;
    
    // 计算文件的SHA-1哈希值
    Sha1Hash compute_sha1(const std::string& file_path) const;
    
    // 将哈希值转换为十六进制字符串
    std::string hash_to_string(const Sha1Hash& hash) const;
    
    // 比较两个哈希值是否相等
    static bool compare_hashes(const Sha1Hash& hash1, const Sha1Hash& hash2) noexcept;
    
private:
    // SHA-1内部实现
    class Sha1Impl {
    public:
        Sha1Impl();
        void update(const uint8_t* data, size_t length);
        Sha1Hash finalize();
        
    private:
        void process_block(const uint8_t* block);
        
        uint32_t h0_, h1_, h2_, h3_, h4_;
        uint8_t buffer_[64];
        size_t buffer_size_;
        uint64_t total_size_;
    };
    
    // 读取文件的缓冲区大小（4KB）
    static constexpr size_t BUFFER_SIZE = 4096;
};

class FileDeduplicator {
public:
    FileDeduplicator() = default;
    
    // 添加文件路径到去重器，如果文件内容已存在则返回false
    bool add_file(const std::string& file_path);
    
    // 检查文件内容是否已存在
    bool exists(const std::string& file_path) const;
    
    // 清理所有记录
    void clear();
    
    // 获取已记录的文件数量
    size_t size() const noexcept;
    
private:
    std::vector<FileHasher::Sha1Hash> stored_hashes_;
    mutable FileHasher hasher_;
};

} // namespace code_tally

#endif // CODE_TALLY_FILE_HASH_H

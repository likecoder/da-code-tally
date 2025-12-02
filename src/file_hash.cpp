#include "file_hash.h"
#include <fstream>
#include <stdexcept>
#include <cstring>
#include <sstream>
#include <iomanip>

namespace code_tally {

// SHA-1常量和辅助函数
namespace {
constexpr uint32_t rotl(uint32_t x, uint32_t n) {
    return (x << n) | (x >> (32 - n));
}

constexpr uint32_t ch(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) ^ (~x & z);
}

constexpr uint32_t parity(uint32_t x, uint32_t y, uint32_t z) {
    return x ^ y ^ z;
}

constexpr uint32_t maj(uint32_t x, uint32_t y, uint32_t z) {
    return (x & y) ^ (x & z) ^ (y & z);
}
}

// Sha1Impl实现
FileHasher::Sha1Impl::Sha1Impl() : h0_(0x67452301), h1_(0xEFCDAB89), h2_(0x98BADCFE), h3_(0x10325476), h4_(0xC3D2E1F0), buffer_size_(0), total_size_(0) {
    std::memset(buffer_, 0, sizeof(buffer_));
}

void FileHasher::Sha1Impl::update(const uint8_t* data, size_t length) {
    const uint8_t* ptr = data;
    size_t remaining = length;
    
    // 填充现有缓冲区
    if (buffer_size_ > 0) {
        size_t to_fill = 64 - buffer_size_;
        if (to_fill > remaining) {
            to_fill = remaining;
        }
        std::memcpy(buffer_ + buffer_size_, ptr, to_fill);
        buffer_size_ += to_fill;
        ptr += to_fill;
        remaining -= to_fill;
        
        if (buffer_size_ == 64) {
            process_block(buffer_);
            buffer_size_ = 0;
        }
    }
    
    // 处理完整的块
    while (remaining >= 64) {
        process_block(ptr);
        ptr += 64;
        remaining -= 64;
    }
    
    // 保存剩余数据到缓冲区
    if (remaining > 0) {
        std::memcpy(buffer_, ptr, remaining);
        buffer_size_ = remaining;
    }
    
    total_size_ += length;
}

void FileHasher::Sha1Impl::process_block(const uint8_t* block) {
    uint32_t w[80];
    
    // 将输入块转换为32位字
    for (int i = 0; i < 16; ++i) {
        w[i] = (static_cast<uint32_t>(block[i * 4]) << 24) |
               (static_cast<uint32_t>(block[i * 4 + 1]) << 16) |
               (static_cast<uint32_t>(block[i * 4 + 2]) << 8) |
               static_cast<uint32_t>(block[i * 4 + 3]);
    }
    
    // 扩展字
    for (int i = 16; i < 80; ++i) {
        w[i] = rotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    }
    
    uint32_t a = h0_;
    uint32_t b = h1_;
    uint32_t c = h2_;
    uint32_t d = h3_;
    uint32_t e = h4_;
    
    // 主循环
    for (int i = 0; i < 20; ++i) {
        uint32_t temp = rotl(a, 5) + ch(b, c, d) + e + 0x5A827999 + w[i];
        e = d;
        d = c;
        c = rotl(b, 30);
        b = a;
        a = temp;
    }
    
    for (int i = 20; i < 40; ++i) {
        uint32_t temp = rotl(a, 5) + parity(b, c, d) + e + 0x6ED9EBA1 + w[i];
        e = d;
        d = c;
        c = rotl(b, 30);
        b = a;
        a = temp;
    }
    
    for (int i = 40; i < 60; ++i) {
        uint32_t temp = rotl(a, 5) + maj(b, c, d) + e + 0x8F1BBCDC + w[i];
        e = d;
        d = c;
        c = rotl(b, 30);
        b = a;
        a = temp;
    }
    
    for (int i = 60; i < 80; ++i) {
        uint32_t temp = rotl(a, 5) + parity(b, c, d) + e + 0xCA62C1D6 + w[i];
        e = d;
        d = c;
        c = rotl(b, 30);
        b = a;
        a = temp;
    }
    
    // 更新哈希值
    h0_ += a;
    h1_ += b;
    h2_ += c;
    h3_ += d;
    h4_ += e;
}

FileHasher::Sha1Hash FileHasher::Sha1Impl::finalize() {
    // 填充消息
    uint8_t padding[64];
    padding[0] = 0x80;
    
    uint64_t bit_count = total_size_ * 8;
    size_t padding_size = buffer_size_ <= 56 ? (56 - buffer_size_) : (56 + 64 - buffer_size_);
    
    if (padding_size > 0) {
        std::memset(padding + 1, 0, 63);
        update(padding, padding_size);
    }
    
    // 添加消息长度（大端格式）
    uint8_t length_block[8];
    for (int i = 0; i < 8; ++i) {
        length_block[7 - i] = static_cast<uint8_t>((bit_count >> (i * 8)) & 0xFF);
    }
    update(length_block, 8);
    
    // 构建最终哈希值
    Sha1Hash result;
    uint32_t* result_ptr = reinterpret_cast<uint32_t*>(result.data());
    
    // 转换为大端格式
    for (int i = 0; i < 5; ++i) {
        uint32_t h = *(&h0_ + i);
        for (int j = 0; j < 4; ++j) {
            result[i * 4 + 3 - j] = static_cast<uint8_t>((h >> (j * 8)) & 0xFF);
        }
    }
    
    return result;
}

// FileHasher实现
FileHasher::Sha1Hash FileHasher::compute_sha1(const std::string& file_path) const {
    std::ifstream file(file_path, std::ios::binary);
    
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file for hashing: " + file_path);
    }
    
    Sha1Impl sha1;
    uint8_t buffer[BUFFER_SIZE];
    
    while (file.read(reinterpret_cast<char*>(buffer), BUFFER_SIZE)) {
        sha1.update(buffer, file.gcount());
    }
    
    // 读取最后一部分数据
    if (file.gcount() > 0) {
        sha1.update(buffer, file.gcount());
    }
    
    file.close();
    return sha1.finalize();
}

std::string FileHasher::hash_to_string(const Sha1Hash& hash) const {
    std::ostringstream oss;
    oss << std::hex << std::setfill('0');
    
    for (uint8_t byte : hash) {
        oss << std::setw(2) << static_cast<int>(byte);
    }
    
    return oss.str();
}

bool FileHasher::compare_hashes(const Sha1Hash& hash1, const Sha1Hash& hash2) noexcept {
    return std::memcmp(hash1.data(), hash2.data(), SHA1_HASH_SIZE) == 0;
}

// FileDeduplicator实现
bool FileDeduplicator::add_file(const std::string& file_path) {
    try {
        FileHasher::Sha1Hash hash = hasher_.compute_sha1(file_path);
        
        // 检查哈希是否已存在
        for (const auto& stored_hash : stored_hashes_) {
            if (FileHasher::compare_hashes(stored_hash, hash)) {
                return false;
            }
        }
        
        stored_hashes_.push_back(hash);
        return true;
    } catch (const std::exception& e) {
        // 如果无法读取文件或计算哈希，视为新文件
        return true;
    }
}

bool FileDeduplicator::exists(const std::string& file_path) const {
    try {
        FileHasher::Sha1Hash hash = hasher_.compute_sha1(file_path);
        
        for (const auto& stored_hash : stored_hashes_) {
            if (FileHasher::compare_hashes(stored_hash, hash)) {
                return true;
            }
        }
    } catch (const std::exception& e) {
        // 如果无法读取文件或计算哈希，视为不存在
    }
    
    return false;
}

void FileDeduplicator::clear() {
    stored_hashes_.clear();
}

size_t FileDeduplicator::size() const noexcept {
    return stored_hashes_.size();
}

} // namespace code_tally

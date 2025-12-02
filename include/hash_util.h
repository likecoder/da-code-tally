#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <array>

class HashUtil {
private:
    // SHA1内部实现结构体
    struct SHA1Context {
        uint32_t state[5];
        uint32_t count[2];
        uint8_t buffer[64];
    };
    
    static void sha1_transform(uint32_t state[5], const uint8_t buffer[64]);
    static void sha1_init(SHA1Context& context);
    static void sha1_update(SHA1Context& context, const uint8_t* data, uint32_t len);
    static void sha1_final(uint8_t digest[20], SHA1Context& context);
    
public:
    // 计算字符串的SHA1哈希
    static std::string calculate_sha1(const std::string_view input);
    
    // 计算文件的SHA1哈希
    static std::string calculate_file_sha1(const std::string& file_path);
    
    // 将二进制哈希转换为十六进制字符串
    static std::string to_hex_string(const uint8_t* digest, size_t length);
};

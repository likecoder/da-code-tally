#include "hash_util.h"
#include <fstream>
#include <cstring>
#include <iomanip>

// 循环左移宏
#define SHA1_ROL(value, bits) (((value) << (bits)) | ((value) >> (32 - (bits))))

// SHA1 常量
#define SHA1_K0 0x5A827999
#define SHA1_K20 0x6ED9EBA1
#define SHA1_K40 0x8F1BBCDC
#define SHA1_K60 0xCA62C1D6

void HashUtil::sha1_transform(uint32_t state[5], const uint8_t buffer[64]) {
    uint32_t a, b, c, d, e;
    uint32_t w[80];

    // 复制输入缓冲区到w数组
    for (int i = 0; i < 16; ++i) {
        w[i] = (static_cast<uint32_t>(buffer[i * 4]) << 24) |
               (static_cast<uint32_t>(buffer[i * 4 + 1]) << 16) |
               (static_cast<uint32_t>(buffer[i * 4 + 2]) << 8) |
               static_cast<uint32_t>(buffer[i * 4 + 3]);
    }

    // 扩展w数组
    for (int i = 16; i < 80; ++i) {
        w[i] = SHA1_ROL(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    }

    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    e = state[4];

    // 四轮变换
    for (int i = 0; i < 20; ++i) {
        uint32_t temp = SHA1_ROL(a, 5) + ((b & c) | ((~b) & d)) + e + w[i] + SHA1_K0;
        e = d;
        d = c;
        c = SHA1_ROL(b, 30);
        b = a;
        a = temp;
    }

    for (int i = 20; i < 40; ++i) {
        uint32_t temp = SHA1_ROL(a, 5) + (b ^ c ^ d) + e + w[i] + SHA1_K20;
        e = d;
        d = c;
        c = SHA1_ROL(b, 30);
        b = a;
        a = temp;
    }

    for (int i = 40; i < 60; ++i) {
        uint32_t temp = SHA1_ROL(a, 5) + ((b & c) | (b & d) | (c & d)) + e + w[i] + SHA1_K40;
        e = d;
        d = c;
        c = SHA1_ROL(b, 30);
        b = a;
        a = temp;
    }

    for (int i = 60; i < 80; ++i) {
        uint32_t temp = SHA1_ROL(a, 5) + (b ^ c ^ d) + e + w[i] + SHA1_K60;
        e = d;
        d = c;
        c = SHA1_ROL(b, 30);
        b = a;
        a = temp;
    }

    // 更新状态
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
}

void HashUtil::sha1_init(SHA1Context& context) {
    context.state[0] = 0x67452301;
    context.state[1] = 0xEFCDAB89;
    context.state[2] = 0x98BADCFE;
    context.state[3] = 0x10325476;
    context.state[4] = 0xC3D2E1F0;
    context.count[0] = context.count[1] = 0;
}

void HashUtil::sha1_update(SHA1Context& context, const uint8_t* data, uint32_t len) {
    uint32_t i = 0;
    uint32_t j = (context.count[0] >> 3) & 63;

    if ((context.count[0] += len << 3) < (len << 3)) {
        context.count[1]++;
    }
    context.count[1] += (len >> 29);

    if ((j + len) > 63) {
        memcpy(&context.buffer[j], data, (i = 64 - j));
        sha1_transform(context.state, context.buffer);

        for (; i + 63 < len; i += 64) {
            sha1_transform(context.state, &data[i]);
        }
        j = 0;
    } else {
        i = 0;
    }

    memcpy(&context.buffer[j], &data[i], len - i);
}

void HashUtil::sha1_final(uint8_t digest[20], SHA1Context& context) {
    uint8_t finalcount[8];
    uint32_t i = (context.count[0] >> 3) & 63;

    // 填充位
    for (int j = 0; j < 8; ++j) {
        finalcount[j] = static_cast<uint8_t>((context.count[(j >= 4 ? 0 : 1)] >> ((3 - (j & 3)) * 8)) & 255);
    }

    sha1_update(context, reinterpret_cast<const uint8_t*>("\x80"), 1);

    while ((i & 63) != 56) {
        i++;
        sha1_update(context, reinterpret_cast<const uint8_t*>("\x00"), 1);
    }

    sha1_update(context, finalcount, 8);

    // 输出摘要
    for (int j = 0; j < 20; ++j) {
        digest[j] = static_cast<uint8_t>((context.state[j >> 2] >> ((3 - (j & 3)) * 8)) & 255);
    }
}

std::string HashUtil::to_hex_string(const uint8_t* digest, size_t length) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (size_t i = 0; i < length; ++i) {
        ss << std::setw(2) << static_cast<int>(digest[i]);
    }
    return ss.str();
}

std::string HashUtil::calculate_sha1(const std::string_view input) {
    SHA1Context context;
    uint8_t digest[20];
    
    sha1_init(context);
    sha1_update(context, reinterpret_cast<const uint8_t*>(input.data()), static_cast<uint32_t>(input.size()));
    sha1_final(digest, context);
    
    return to_hex_string(digest, 20);
}

std::string HashUtil::calculate_file_sha1(const std::string& file_path) {
    std::ifstream file(file_path, std::ios::binary);
    if (!file.is_open()) {
        return "";
    }

    SHA1Context context;
    uint8_t digest[20];
    char buffer[8192];
    
    sha1_init(context);
    
    while (file.good()) {
        file.read(buffer, sizeof(buffer));
        std::streamsize bytes_read = file.gcount();
        if (bytes_read > 0) {
            sha1_update(context, reinterpret_cast<uint8_t*>(buffer), static_cast<uint32_t>(bytes_read));
        }
    }
    
    sha1_final(digest, context);
    return to_hex_string(digest, 20);
}

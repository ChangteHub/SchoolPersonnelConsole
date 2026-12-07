#include "crypto.h"

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <random>
#include <sstream>

namespace schoolcrypto {

namespace {

// SHA-256 轮函数使用的 64 个常量（前 64 个素数 3,5,7... 的立方根小数部分前 32 位）
const uint32_t K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1,
    0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
    0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
    0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b,
    0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
    0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};

// 32 位循环右移：SHA-256 的 σ/Σ 函数由多个不同位数的循环右移组合而成
inline uint32_t rotr(uint32_t value, unsigned bits) {
    return (value >> bits) | (value << (32 - bits));
}

// 处理一个 64 字节分组，更新 8 个 32 位状态字
// 处理一个 64 字节分组：先扩展成 64 个 32 位字，再执行 64 轮压缩
void processChunk(const unsigned char* chunk, uint32_t state[8]) {
    uint32_t w[64];
    for (int i = 0; i < 16; ++i) {
        w[i] = (uint32_t(chunk[i * 4]) << 24) | (uint32_t(chunk[i * 4 + 1]) << 16) |
               (uint32_t(chunk[i * 4 + 2]) << 8) | uint32_t(chunk[i * 4 + 3]);
    }
    for (int i = 16; i < 64; ++i) {
        uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
        uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
    uint32_t e = state[4], f = state[5], g = state[6], h = state[7];
    for (int i = 0; i < 64; ++i) {
        uint32_t s1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + s1 + ch + K[i] + w[i];
        uint32_t s0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = s0 + maj;
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    state[0] += a; state[1] += b; state[2] += c; state[3] += d;
    state[4] += e; state[5] += f; state[6] += g; state[7] += h;
}

}  // namespace

// SHA-256 主函数：填充消息、逐块压缩、把 8 个状态字输出为十六进制
std::string sha256(const std::string& message) {
    // 初始状态：前 8 个素数 2,3,5,7... 的平方根小数部分前 32 位
    uint32_t state[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                         0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};

    // 消息填充：末尾追加 0x80 与若干 0x00 到 56 mod 64，再补 64 位大端比特长度
    std::string padded = message;
    // 填充规则：先追加 0x80，再补零到 56 mod 64
    padded.push_back(static_cast<char>(0x80));
    while (padded.size() % 64 != 56) padded.push_back('\0');
    // 末尾追加 64 位大端比特长度
    uint64_t bits = static_cast<uint64_t>(message.size()) * 8;
    for (int shift = 56; shift >= 0; shift -= 8) {
        padded.push_back(static_cast<char>((bits >> shift) & 0xff));
    }

    for (size_t offset = 0; offset < padded.size(); offset += 64) {
    // 每个 64 字节分组依次参与压缩
        processChunk(reinterpret_cast<const unsigned char*>(padded.data()) + offset,
                     state);
    }

    std::ostringstream out;
    for (int i = 0; i < 8; ++i) {
        out << std::hex << std::setfill('0') << std::setw(8) << state[i];
    }
    return out.str();
}

// 生成随机盐：混合高精度时钟与 random_device，避免每次启动得到相同序列
std::string generateSalt() {
    std::mt19937_64 engine(static_cast<uint64_t>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count() ^
        (static_cast<uint64_t>(std::random_device{}()) << 32)));
    uint64_t value = (static_cast<uint64_t>(engine()) << 32) ^ engine();
    std::ostringstream out;
    out << std::hex << std::setfill('0') << std::setw(16) << value;
    return out.str();
}

// 口令散列：先计算 sha256(盐 + 口令)，再迭代计算 sha256(前一轮散列 + 盐)
std::string hashPassword(const std::string& password, const std::string& salt,
                         int iterations) {
    std::string digest = sha256(salt + password);
    for (int i = 1; i < iterations; ++i) {
        digest = sha256(digest + salt);
    }
    return digest;
}

}  // namespace schoolcrypto

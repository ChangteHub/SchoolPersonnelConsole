#ifndef CRYPTO_H
#define CRYPTO_H

#include <string>

// 纯 C++ 实现的 SHA-256 摘要与口令散列，不依赖任何第三方库。
// 纯 C++ 实现的 SHA-256 摘要与口令散列，不依赖任何第三方库。
// 加密工具命名空间：提供摘要、随机盐和口令散列
namespace schoolcrypto {

    // 返回 64 个十六进制字符的 SHA-256 摘要
    // 计算 SHA-256：输入任意字节串，返回 64 位十六进制摘要
    std::string sha256(const std::string& message);

    // 生成 16 位十六进制随机盐
    // 生成 16 位十六进制随机盐，用于抵抗彩虹表
    std::string generateSalt();

    // 口令散列：盐拼接口令后迭代散列 iterations 轮，防止直接查表反推
    // 口令散列：盐 + 口令先做一次摘要，再迭代 2048 轮，增加暴力破解成本
    std::string hashPassword(const std::string& password,
                             const std::string& salt,
                             int iterations = 2048);

}  // namespace schoolcrypto

#endif  // CRYPTO_H

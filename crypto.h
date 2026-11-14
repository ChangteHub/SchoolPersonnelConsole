#ifndef CRYPTO_H
#define CRYPTO_H

#include <string>

// 纯 C++ 实现的 SHA-256 摘要与口令散列，不依赖任何第三方库（实验五/十一综合运用）。
namespace schoolcrypto {

    // 返回 64 个十六进制字符的 SHA-256 摘要
    std::string sha256(const std::string& message);

    // 生成 16 位十六进制随机盐
    std::string generateSalt();

    // 口令散列：盐拼接口令后迭代散列 iterations 轮，防止直接查表反推
    std::string hashPassword(const std::string& password,
                             const std::string& salt,
                             int iterations = 2048);

}  // namespace schoolcrypto

#endif  // CRYPTO_H

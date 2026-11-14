#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <map>
#include <string>

// 登录账号：绑定工号或学号，密码只保存盐和散列，绝不保存明文。
class Account {
public:
    std::string id;     // 绑定的工号/学号（管理员为自定义编号）
    std::string salt;   // 随机盐
    std::string hash;   // 口令散列
    bool admin;         // 是否管理员账号

    Account() : admin(false) {}
    Account(const std::string& id, const std::string& salt,
            const std::string& hash, bool admin = false)
        : id(id), salt(salt), hash(hash), admin(admin) {}
};

// 账号管理：accounts.txt 文本文件持久化，map 按编号快速查找（实验五/十/十一综合运用）。
class AccountManager {
public:
    explicit AccountManager(const std::string& filename = "accounts.txt");

    bool load();      // 读取账号文件，文件不存在返回 false
    void save() const;
    bool hasAdmin() const;
    void ensureDefaultAdmin();  // 无管理员时创建 admin/123456 并提示

    bool create(const std::string& id, const std::string& password,
                bool admin = false);          // 开户：生成盐并保存散列
    bool verify(const std::string& id, const std::string& password,
                bool needAdmin = false) const;  // 登录校验
    bool changePassword(const std::string& id, const std::string& newPassword);
    bool remove(const std::string& id);       // 销户时删除账号
    bool rebind(const std::string& oldId, const std::string& newId);  // 编号变更同步
    bool exists(const std::string& id) const;

private:
    std::map<std::string, Account> table;  // key = 编号
    std::string filename;
};

#endif  // ACCOUNT_H

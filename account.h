#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <map>
#include <string>

// 本文件定义登录账号及账号管理器：账号文件只保存“盐 + 散列”，不保存明文密码。
#include <map>
#include <string>

// 登录账号：绑定工号或学号，密码只保存盐和散列，绝不保存明文。
// 单个登录账号：一个账号绑定一个工号/学号，管理员账号使用自定义编号
class Account {
public:
    std::string id;     // 绑定的工号/学号（管理员为自定义编号）
    std::string salt;   // 随机盐
    std::string hash;   // 口令散列
    bool admin;         // true 表示管理员账号；管理员可管理全部人员和账号

    // 默认构造：默认是普通账号
    Account() : admin(false) {}
    Account(const std::string& id, const std::string& salt,
            const std::string& hash, bool admin = false)
        : id(id), salt(salt), hash(hash), admin(admin) {}
};

// 账号管理器：accounts.txt 文本文件持久化，map 按编号快速查找。
// 账号管理器：负责账号的读取、保存、创建、校验、改密和删除
class AccountManager {
public:
    explicit AccountManager(const std::string& filename = "accounts.txt");

    // 从 accounts.txt 逐行读取账号；文件不存在时返回 false（首次运行）
    bool load();      // 读取账号文件，文件不存在返回 false
    // 把内存中的账号表写回 accounts.txt
    void save() const;
    // 判断当前是否至少有一个管理员账号
    bool hasAdmin() const;
    // 首次运行时自动创建默认管理员（账号 admin、密码 123456）
    void ensureDefaultAdmin();  // 无管理员时创建 admin/123456 并提示

    // 创建账号：生成随机盐，保存口令散列；编号重复时返回 false
    bool create(const std::string& id, const std::string& password,
                bool admin = false);          // 开户：生成盐并保存散列
    // 登录校验：用保存的盐重新计算散列并比对；needAdmin 要求管理员身份
    bool verify(const std::string& id, const std::string& password,
                bool needAdmin = false) const;  // 登录校验
    // 修改密码：同时更换盐与散列，使旧密码立即失效
    bool changePassword(const std::string& id, const std::string& newPassword);
    // 删除账号（个人销户或管理员关闭账号时调用）
    bool remove(const std::string& id);       // 销户时删除账号
    // 人员编号变化时，把账号从旧编号迁移到新编号
    bool rebind(const std::string& oldId, const std::string& newId);  // 编号变更同步
    // 判断某编号是否已注册账号
    bool exists(const std::string& id) const;

private:
    std::map<std::string, Account> table;  // key = 编号
    std::string filename;
};

#endif  // ACCOUNT_H

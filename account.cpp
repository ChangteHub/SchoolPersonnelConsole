#include "account.h"
#include "crypto.h"
#include "utils.h"

#include <fstream>
#include <iostream>
#include <vector>

using std::cout;
using std::ifstream;
using std::ofstream;
using std::string;

// 构造函数：只保存账号文件路径，实际读取由 load() 完成
AccountManager::AccountManager(const string& filename) : filename(filename) {}

// 逐行读取：类型|编号|盐|散列
// 读取账号文件：每行格式为“类型|编号|盐|散列”，类型为 admin 或 user
bool AccountManager::load() {
    ifstream in(filename.c_str());
    if (!in) return false;
    table.clear();
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        // 拆分“类型|编号|盐|散列”四个字段
        vector<string> fields = split(line, '|');
        if (fields.size() < 4) continue;
        // 首字段为 admin 表示管理员账号
        bool admin = fields[0] == "admin";
        table[fields[1]] = Account(fields[1], fields[2], fields[3], admin);
    }
    return true;
}

// 保存账号文件：按编号顺序逐行写出，密码只写散列
void AccountManager::save() const {
    ofstream out(filename.c_str());
    if (!out) {
        cout << "无法写入账号文件: " << filename << "\n";
        return;
    }
    for (std::map<string, Account>::const_iterator it = table.begin();
         it != table.end(); ++it) {
        // 按“类型|编号|盐|散列”逐行写出
        out << (it->second.admin ? "admin" : "user") << '|' << it->second.id << '|'
            << it->second.salt << '|' << it->second.hash << '\n';
    }
}

// 遍历账号表，确认是否存在管理员账号
bool AccountManager::hasAdmin() const {
    for (std::map<string, Account>::const_iterator it = table.begin();
         it != table.end(); ++it) {
        if (it->second.admin) return true;
    }
    return false;
}

// 首次运行没有管理员时创建默认账号 admin/123456，并提示用户尽快修改
void AccountManager::ensureDefaultAdmin() {
    if (hasAdmin()) return;
    // 默认管理员账号：admin / 123456
    create("admin", "123456", true);
    cout << "[提示] 已创建默认管理员账号 admin（密码 123456），请登录后修改密码。\n";
    save();
}

// 开户：生成随机盐并保存“盐+口令散列”，文件中不含明文密码。
// 创建账号：编号必须唯一；生成随机盐后计算口令散列并写入文件
bool AccountManager::create(const string& id, const string& password, bool admin) {
    if (table.count(id) != 0) return false;
    // 每个账号使用独立随机盐，避免相同密码得到相同散列
    string salt = schoolcrypto::generateSalt();
    table[id] = Account(id, salt, schoolcrypto::hashPassword(password, salt), admin);
    save();
    return true;
}

// 登录校验：用账号中保存的盐重新散列输入口令，比对结果是否一致。
// 登录校验：账号必须存在；管理员登录还要求 admin 标记为 true
bool AccountManager::verify(const string& id, const string& password,
                            bool needAdmin) const {
    std::map<string, Account>::const_iterator it = table.find(id);
    if (it == table.end()) return false;
    if (needAdmin && !it->second.admin) return false;
    // 用保存的盐重新计算散列，与文件中保存的散列比较
    return schoolcrypto::hashPassword(password, it->second.salt) == it->second.hash;
}

// 改密码：同时更换盐，使旧散列立即失效。
// 修改密码：重新生成盐和散列，旧散列立即失效
bool AccountManager::changePassword(const string& id, const string& newPassword) {
    std::map<string, Account>::iterator it = table.find(id);
    if (it == table.end()) return false;
    // 换密码同时换盐，旧散列立即失效
    it->second.salt = schoolcrypto::generateSalt();  // 换密码同时换盐
    it->second.hash = schoolcrypto::hashPassword(newPassword, it->second.salt);
    save();
    return true;
}

// 删除账号：从 map 中移除并返回是否存在
bool AccountManager::remove(const string& id) { return table.erase(id) > 0; }

// 编号迁移：把旧编号的账号改名到新编号，若新编号已存在则拒绝
bool AccountManager::rebind(const string& oldId, const string& newId) {
    std::map<string, Account>::iterator it = table.find(oldId);
    if (it == table.end()) return false;
    if (table.count(newId) != 0) return false;
    Account moved = it->second;
    moved.id = newId;
    table.erase(oldId);
    table[newId] = moved;
    save();
    return true;
}

// 查询编号是否已注册
bool AccountManager::exists(const string& id) const { return table.count(id) != 0; }

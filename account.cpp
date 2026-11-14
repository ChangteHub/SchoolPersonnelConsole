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

AccountManager::AccountManager(const string& filename) : filename(filename) {}

// 逐行读取：类型|编号|盐|散列
bool AccountManager::load() {
    ifstream in(filename.c_str());
    if (!in) return false;
    table.clear();
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        vector<string> fields = split(line, '|');
        if (fields.size() < 4) continue;
        bool admin = fields[0] == "admin";
        table[fields[1]] = Account(fields[1], fields[2], fields[3], admin);
    }
    return true;
}

void AccountManager::save() const {
    ofstream out(filename.c_str());
    if (!out) {
        cout << "无法写入账号文件: " << filename << "\n";
        return;
    }
    for (std::map<string, Account>::const_iterator it = table.begin();
         it != table.end(); ++it) {
        out << (it->second.admin ? "admin" : "user") << '|' << it->second.id << '|'
            << it->second.salt << '|' << it->second.hash << '\n';
    }
}

bool AccountManager::hasAdmin() const {
    for (std::map<string, Account>::const_iterator it = table.begin();
         it != table.end(); ++it) {
        if (it->second.admin) return true;
    }
    return false;
}

void AccountManager::ensureDefaultAdmin() {
    if (hasAdmin()) return;
    create("admin", "123456", true);
    cout << "[提示] 已创建默认管理员账号 admin（密码 123456），请登录后修改密码。\n";
    save();
}

// 开户：生成随机盐并保存“盐+口令散列”，文件中不含明文密码。
bool AccountManager::create(const string& id, const string& password, bool admin) {
    if (table.count(id) != 0) return false;
    string salt = schoolcrypto::generateSalt();
    table[id] = Account(id, salt, schoolcrypto::hashPassword(password, salt), admin);
    save();
    return true;
}

// 登录校验：用账号中保存的盐重新散列输入口令，比对结果是否一致。
bool AccountManager::verify(const string& id, const string& password,
                            bool needAdmin) const {
    std::map<string, Account>::const_iterator it = table.find(id);
    if (it == table.end()) return false;
    if (needAdmin && !it->second.admin) return false;
    return schoolcrypto::hashPassword(password, it->second.salt) == it->second.hash;
}

// 改密码：同时更换盐，使旧散列立即失效。
bool AccountManager::changePassword(const string& id, const string& newPassword) {
    std::map<string, Account>::iterator it = table.find(id);
    if (it == table.end()) return false;
    it->second.salt = schoolcrypto::generateSalt();  // 换密码同时换盐
    it->second.hash = schoolcrypto::hashPassword(newPassword, it->second.salt);
    save();
    return true;
}

bool AccountManager::remove(const string& id) { return table.erase(id) > 0; }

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

bool AccountManager::exists(const string& id) const { return table.count(id) != 0; }

#ifndef PERSONMANAGER_H
#define PERSONMANAGER_H

#include "account.h"
#include "person.h"
#include <vector>

// 人员信息管理系统：登录控制（开户/销户/登录）+ 档案管理 + 文件自动持久化
class PersonManager {
private:
    std::vector<Person*> people;  // 使用基类指针实现多态
    AccountManager accounts;      // 登录账号（map 存储，accounts.txt 持久化）

    // 内部工具
    void clearPeople();
    Person* createPersonFromLine(const std::string& line) const;
    int findIndexById(const std::string& id) const;
    Person* inputPersonOfType(int choice);  // 按类别从键盘录入新对象
    void autoSave();                        // 增删改后自动写档案文件和账号文件

    // 菜单层级：登录 -> 管理员/个人
    void adminMenu(const std::string& adminId);
    void personalMenu(const std::string& id);
    void registerAccount();                       // 开户：录入档案并设置密码
    void provisionAccount();                      // 管理员为已有档案开通账号
    void cancelSelfAccount(const std::string& id);  // 个人销户
    static bool inputNewPassword(std::string& password);  // 两次输入并校验

public:
    PersonManager();
    ~PersonManager();

    // 档案功能操作（管理员）
    void addPerson();
    void deletePerson();
    void modifyPerson();
    void searchPerson() const;
    void displayAll() const;
    void statistics() const;
    void sortByAge() const;
    void sortBySalary() const;

    // 文件操作
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    // 登录主菜单
    void menu();
};

#endif  // PERSONMANAGER_H

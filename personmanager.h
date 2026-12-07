#ifndef PERSONMANAGER_H
#define PERSONMANAGER_H

#include "account.h"
#include "person.h"
#include <vector>

// 人员信息管理系统：登录控制（开户/销户/登录）+ 档案管理 + 文件自动持久化
// 数据文件：school_data.txt 保存人员档案，accounts.txt 保存登录账号
// 人员信息管理系统：登录控制（开户/销户/登录）+ 档案管理 + 文件自动持久化
class PersonManager {
private:
    std::vector<Person*> people;  // 使用基类指针实现多态
    AccountManager accounts;      // 登录账号（map 存储，accounts.txt 持久化）

    // 内部工具
    // 释放 vector 中所有 new 出来的人员对象
    void clearPeople();
    // 根据一行文本（首字段为类别）重建对应的派生类对象
    Person* createPersonFromLine(const std::string& line) const;
    // 按编号查找人员在 vector 中的下标，找不到返回 -1
    int findIndexById(const std::string& id) const;
    // 按菜单选择创建对应派生类对象并完成键盘录入
    Person* inputPersonOfType(int choice);  // 按类别从键盘录入新对象
    // 增删改后自动保存：档案写 school_data.txt，账号写 accounts.txt
    void autoSave();                        // 增删改后自动写档案文件和账号文件

    // 菜单层级：登录 -> 管理员/个人
    // 管理员菜单：人员增删改查、统计排序、开通账号、修改密码
    void adminMenu(const std::string& adminId);
    // 个人菜单：查看本人资料、修改密码、本人销户
    void personalMenu(const std::string& id);
    // 开户：未登录用户自助录入档案并设置密码
    void registerAccount();                       // 开户：录入档案并设置密码
    // 管理员为已有人员档案开通个人登录账号
    void provisionAccount();                      // 管理员为已有档案开通账号
    // 个人销户：再次验证密码后删除本人档案与账号
    void cancelSelfAccount(const std::string& id);  // 个人销户
    // 两次输入新密码，检查长度与一致性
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

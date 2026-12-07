#include "personmanager.h"
#include "teacher.h"
#include "adminstaff.h"
#include "student.h"
#include "worker.h"
#include "graduate.h"
#include "utils.h"
#include "console_ui.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using std::cout;
using std::cin;
using std::string;

static const string kDataFile = "school_data.txt";     // 人员档案文件（题目要求存于文件）
static const string kAccountFile = "accounts.txt";     // 登录账号文件（盐+散列，无明文密码）

// 构造函数：启动时载入账号和人员档案；没有管理员时创建默认管理员
PersonManager::PersonManager() {
    // 启动时自动加载已有数据，保证数据跨运行保留
    if (accounts.load()) {
        cout << "[启动] 已从 " << kAccountFile << " 载入账号信息。\n";
    }
    ifstream test(kDataFile.c_str());
    if (test) {
        loadFromFile(kDataFile);
    }
    accounts.ensureDefaultAdmin();
}

// 析构函数：释放所有动态创建的人员对象
PersonManager::~PersonManager() {
    clearPeople();
}

// 释放 vector 中的每个派生对象并清空容器，避免内存泄漏
void PersonManager::clearPeople() {
    for (size_t i = 0; i < people.size(); ++i) {
        delete people[i];
    }
    people.clear();
}

int PersonManager::findIndexById(const string& id) const {
    for (size_t i = 0; i < people.size(); ++i) {
        if (people[i]->getId() == id) return (int)i;
    }
    return -1;
}

// 按类别从键盘录入新对象（供添加/修改/开户复用）
// 按类别创建 Teacher/Admin/Undergraduate/Worker/GraduateStudent 并录入
Person* PersonManager::inputPersonOfType(int choice) {
    // 查询方式一：按唯一编号精确查找
    if (choice == 1) {
        Teacher* t = new Teacher();
        t->input();
        return t;
    // 查询方式二：按姓名查找，可能有重名，全部显示
    } else if (choice == 2) {
        AdminStaff* a = new AdminStaff();
        a->input();
        return a;
    // 查询方式三：按人员类别筛选
    } else if (choice == 3) {
        Undergraduate* u = new Undergraduate();
        u->input();
        return u;
    } else if (choice == 4) {
        Worker* w = new Worker();
        w->input();
        return w;
    } else if (choice == 5) {
        GraduateStudent* g = new GraduateStudent();
        g->input();
        return g;
    }
    return NULL;
}

// 增删改后自动持久化，保证数据不因程序退出而丢失
// 自动持久化：人员写 school_data.txt，账号写 accounts.txt
void PersonManager::autoSave() {
    saveToFile(kDataFile);
    accounts.save();
}

// 添加人员（管理员）
// 添加人员：选择类别、录入、检查编号唯一后加入容器并自动保存
void PersonManager::addPerson() {
    cout << "\n===== 添加人员 =====\n";
    cout << "1. 教师\n";
    cout << "2. 行政人员\n";
    cout << "3. 学生\n";
    cout << "4. 普通工作者\n";
    cout << "5. 研究生\n";
    cout << "0. 返回\n";
    int choice = readInt("请选择类别: ");

    // 根据菜单选择创建对应派生类对象，并完成该类别字段的录入
    Person* p = inputPersonOfType(choice);
    if (p == NULL) {
        ui::failure("无效选择！");
        return;
    }

    // 检查工号是否重复
    // 开户前检查编号是否已有档案或账号，避免重复注册
    if (findIndexById(p->getId()) != -1) {
        ui::failure("工号或学号已存在，添加失败！");
        delete p;
        return;
    }
    if (accounts.exists(p->getId())) {
        cout << "[提示] 该编号已有登录账号，档案添加后将自动绑定该账号。\n";
    }

    // 编号唯一后加入容器，并立即写回数据文件
    people.push_back(p);
    ui::success("添加成功！");
    autoSave();  // 自动写入 school_data.txt
}

// 删除人员（管理员）
// 删除人员：确认后释放对象、同步注销账号并自动保存
void PersonManager::deletePerson() {
    cout << "\n===== 删除人员 =====\n";
    if (people.empty()) {
        cout << "当前没有任何人员记录！\n";
        return;
    }
    string id;
    cout << "请输入要删除的工号或学号: ";
    cin >> id;

    int idx = findIndexById(id);
    if (idx == -1) {
        cout << "未找到该编号对应的人员！\n";
        return;
    }

    // 先显示待删除人员，要求管理员二次确认，避免误删
    cout << "找到以下人员:\n";
    cout << *people[idx] << "\n";
    // 显示原档案，再按原类别重新录入全部字段
    people[idx]->display();
    string confirm;
    cout << "确认删除？(y/n): ";
    cin >> confirm;
    if (confirm == "y" || confirm == "Y") {
        // 释放人员对象并从容器移除，同时注销绑定的登录账号
        delete people[idx];
        people.erase(people.begin() + idx);
    // 已有账号时不再重复开通，由本人直接登录即可
        if (accounts.exists(id)) {
            accounts.remove(id);  // 档案删除连带注销登录账号
            cout << "已同步注销该编号的登录账号。\n";
        }
        ui::success("删除成功！");
        autoSave();
    } else {
        cout << "已取消删除。\n";
    }
}

// 修改人员（管理员）
// 修改人员：按原类型重新录入，编号变化时同步迁移登录账号
void PersonManager::modifyPerson() {
    cout << "\n===== 修改人员 =====\n";
    if (people.empty()) {
        cout << "当前没有任何人员记录！\n";
        return;
    }
    string id;
    cout << "请输入要修改的工号或学号: ";
    cin >> id;

    int idx = findIndexById(id);
    if (idx == -1) {
        cout << "未找到该编号对应的人员！\n";
        return;
    }

    cout << "当前信息:\n";
    people[idx]->display();

    cout << "请重新录入该人员的信息:\n";
    string type = people[idx]->getType();
    int choice;
    if (type == "教师") choice = 1;
    else if (type == "行政人员") choice = 2;
    else if (type == "学生" || type == "本科生") choice = 3;
    else if (type == "普通工作者") choice = 4;
    else choice = 5;  // 研究生

    Person* p = inputPersonOfType(choice);
    if (p == NULL) return;

    // 编号被修改时，检查新编号是否已被其他人占用
    if (p->getId() != id && findIndexById(p->getId()) != -1) {
        cout << "该工号或学号已被其他人使用，修改失败！\n";
        delete p;
        return;
    }

    delete people[idx];
    // 释放旧对象，用新录入的对象替换，并处理账号编号迁移
    people[idx] = p;
    ui::success("修改成功！");
    // 编号变化时同步迁移登录账号
    if (p->getId() != id && accounts.exists(id)) {
        if (accounts.rebind(id, p->getId())) {
            cout << "登录账号已同步绑定到新编号 " << p->getId() << "。\n";
        }
    }
    autoSave();
}

// 查询人员（管理员）
// 查询人员：支持按编号、姓名或类别查询并显示详细档案
void PersonManager::searchPerson() const {
    cout << "\n===== 查询人员 =====\n";
    if (people.empty()) {
        cout << "当前没有任何人员记录！\n";
        return;
    }
    cout << "1. 按工号或学号查询\n";
    cout << "2. 按姓名查询\n";
    cout << "3. 按类别查询\n";
    cout << "0. 返回\n";
    int choice = readInt("请选择查询方式: ");

    if (choice == 1) {
        string id;
        cout << "请输入工号或学号: ";
        cin >> id;
        int idx = findIndexById(id);
        if (idx == -1) {
            cout << "未找到该人员！\n";
        } else {
            people[idx]->display();
        }
    } else if (choice == 2) {
        string name;
        cout << "请输入姓名: ";
        cin >> name;
        bool found = false;
        for (size_t i = 0; i < people.size(); ++i) {
            if (people[i]->getName() == name) {
                people[i]->display();
                found = true;
            }
        }
        if (!found) cout << "未找到该姓名的人员！\n";
    } else if (choice == 3) {
        cout << "1. 教师\n2. 行政人员\n3. 学生\n4. 普通工作者\n5. 研究生\n";
        int t = readInt("请选择类别: ");
        ui::failure("无效选择！");
        string type = t == 1 ? "教师" : t == 2 ? "行政人员" : t == 3 ? "本科生" : t == 4 ? "普通工作者" : "研究生";
        bool found = false;
        for (size_t i = 0; i < people.size(); ++i) {
            if (people[i]->getType() == type || (type == "本科生" && people[i]->getType() == "学生")) {
                people[i]->display();
                found = true;
            }
        }
        if (!found) cout << "未找到该类别的人员！\n";
    } else if (choice == 0) {
        return;
    } else {
        ui::failure("无效选择！");
    }
}

// 打印表头
// 打印人员表格表头，各列宽度与 displayRow 对齐
static void printHeader() {
    std::ostringstream header;
    header << left << setw(16) << "类别"
           << setw(12) << "工号/学号"
           << setw(12) << "姓名"
           << setw(8) << "性别"
           << setw(6) << "年龄"
           << setw(16) << "电话"
           << setw(18) << "院系/部门"
           << setw(12) << "职称/岗位/专业"
           << setw(12) << "工资"
           << std::endl;
    cout << ui::paint(header.str(), ui::BOLD + ui::CYAN);
    cout << string(112, '-') << "\n";
}

// 显示所有人员
// 显示全部人员：基类指针调用虚函数，多态输出不同类别的字段
void PersonManager::displayAll() const {
    cout << "\n===== 全部人员列表 =====\n";
    if (people.empty()) {
        cout << "当前没有任何人员记录！\n";
        return;
    }
    printHeader();
    for (size_t i = 0; i < people.size(); ++i) {
        people[i]->displayRow();
        cout << "\n";
    }
    cout << "共 " << people.size() << " 条记录。\n";
}

// 统计信息
// 统计人员构成、工资与平均年龄，并绘制文本柱状图
void PersonManager::statistics() const {
    cout << "\n===== 统计信息 =====\n";
    int total = (int)people.size();
    int teacherCount = 0, adminCount = 0, studentCount = 0, workerCount = 0;
    double totalSalary = 0;
    int ageSum = 0;

    for (size_t i = 0; i < people.size(); ++i) {
        if (people[i]->getType() == "教师") teacherCount++;
        else if (people[i]->getType() == "行政人员") adminCount++;
        else if (dynamic_cast<Student*>(people[i])) studentCount++;
        else if (people[i]->getType() == "普通工作者") workerCount++;
        totalSalary += people[i]->getSalary();
        ageSum += people[i]->getAge();
    }

    // 简单可视化：用文本柱状图展示人员构成
    int maxCount = std::max(std::max(teacherCount, adminCount),
                            std::max(studentCount, workerCount));
    cout << std::endl << "--- 人员构成柱状图 ---" << std::endl;
    ui::bar("教师", teacherCount, maxCount);
    ui::bar("行政人员", adminCount, maxCount);
    ui::bar("学生", studentCount, maxCount);
    ui::bar("普通工作者", workerCount, maxCount);
    cout << "内存中人员对象: " << Person::getLiveCount() << "\n";
    cout << "总人数: " << total << "\n";
    cout << "教师人数: " << teacherCount << "\n";
    cout << "行政人员数: " << adminCount << "\n";
    cout << "学生人数: " << studentCount << "\n";
    cout << "普通工作者人数: " << workerCount << "\n";
    cout << fixed << setprecision(2);
    // 工资统计只累加教师、行政人员和普通工作者，学生不计入
    cout << "教职工工资总额: " << totalSalary << "\n";
    if (total > 0) {
        cout << "平均年龄: " << fixed << setprecision(1)
             << (double)ageSum / total << "\n";
    }
    const int employees = teacherCount + adminCount + workerCount;
    cout << "教职工平均工资: " << fixed << setprecision(2)
         << (employees ? totalSalary / employees : 0) << "\n";
}

// 按年龄排序(升序)
// 按年龄升序排序：复制指针数组后排序，不改变原容器顺序
void PersonManager::sortByAge() const {
    cout << "\n===== 按年龄排序(升序) =====\n";
    if (people.empty()) {
        cout << "当前没有任何人员记录！\n";
        return;
    }
    vector<Person*> tmp = people;
    // 复制指针数组后排序，避免改变原容器的显示顺序
    std::sort(tmp.begin(), tmp.end(),
              [](Person* a, Person* b) { return a->getAge() < b->getAge(); });
    printHeader();
    for (size_t i = 0; i < tmp.size(); ++i) {
        tmp[i]->displayRow();
        cout << "\n";
    }
}

// 按工资排序(降序)
// 按工资降序排序：学生不参与工资排序，统一排在最后
void PersonManager::sortBySalary() const {
    cout << "\n===== 按工资排序(降序) =====\n";
    if (people.empty()) {
        cout << "当前没有任何人员记录！\n";
        return;
    }
    vector<Person*> tmp = people;
    // 工资降序排序；学生不领工资，统一排在最后
    std::sort(tmp.begin(), tmp.end(),
              [](Person* a, Person* b) {
                  if (dynamic_cast<Student*>(a) || dynamic_cast<Student*>(b))
                      return !dynamic_cast<Student*>(a) && dynamic_cast<Student*>(b);
                  return a->getSalary() > b->getSalary();
              });
    printHeader();
    for (size_t i = 0; i < tmp.size(); ++i) {
        tmp[i]->displayRow();
        cout << "\n";
    }
}

// 保存到文件（ofstream 文本输出，Person::save 虚函数多态写入）
// 保存人员：ofstream 逐行调用多态 save() 写出文本文件
void PersonManager::saveToFile(const string& filename) const {
    // 以文本方式打开文件；派生类的 save() 负责写出各自字段
    ofstream ofs(filename.c_str());
    if (!ofs) {
        cout << "无法打开文件进行写入: " << filename << "\n";
        return;
    }
    for (size_t i = 0; i < people.size(); ++i) {
        people[i]->save(ofs);
    }
    ofs.close();
    cout << "已成功保存 " << people.size() << " 条记录到 " << filename << "\n";
}

// 从文件加载（ifstream 逐行读入，createPersonFromLine 多态重建对象）
// 加载人员：ifstream 逐行读取，按类别重建派生对象
void PersonManager::loadFromFile(const string& filename) {
    ifstream ifs(filename.c_str());
    if (!ifs) {
        cout << "无法打开文件: " << filename << "\n";
        return;
    }
    // 加载前先清空当前内存中的记录，避免重复
    clearPeople();  // 加载前清空现有数据
    string line;
    while (getline(ifs, line)) {
        if (line.empty()) continue;
        Person* p = createPersonFromLine(line);
        if (p != NULL) {
            // 跳过重复工号
            if (findIndexById(p->getId()) == -1) {
                people.push_back(p);
            } else {
                delete p;
            }
        }
    }
    ifs.close();
    cout << "已从 " << filename << " 加载 " << people.size() << " 条记录。\n";
}

// 根据一行文本创建人员对象（多态重建）
// 解析一行人员记录：首字段为 Teacher/Admin/Student/Graduate/Worker
Person* PersonManager::createPersonFromLine(const string& line) const {
    vector<string> f = split(line, '|');
    if (f.empty()) return NULL;

    // 根据首字段判断类别，再用剩余字段调用对应构造函数
    if (f[0] == "Teacher" && f.size() >= 9) {
        return new Teacher(f[1], f[2], f[3], atoi(f[4].c_str()),
                           f[5], f[6], f[7], atof(f[8].c_str()));
    } else if (f[0] == "Admin" && f.size() >= 9) {
        return new AdminStaff(f[1], f[2], f[3], atoi(f[4].c_str()),
                              f[5], f[6], f[7], atof(f[8].c_str()));
    } else if (f[0] == "Student" && f.size() >= 10) {
        return new Undergraduate(f[1], f[2], f[3], atoi(f[4].c_str()), f[5], f[6],
                           f[7], f[8], atoi(f[9].c_str()));
    } else if (f[0] == "Graduate" && f.size() >= 12) {
        return new GraduateStudent(f[1], f[2], f[3], atoi(f[4].c_str()), f[5], f[6], f[7], f[8], atoi(f[9].c_str()), f[10], f[11]);
    } else if (f[0] == "Worker" && f.size() >= 9) {
        return new Worker(f[1], f[2], f[3], atoi(f[4].c_str()),
                          f[5], f[6], f[7], atof(f[8].c_str()));
    }
    return NULL;
}

// 新密码输入：两次一致且不少于 6 位
// 输入新密码：长度不少于 6 位，且两次输入必须一致
bool PersonManager::inputNewPassword(string& password) {
    cout << "设置密码（不少于 6 位，不能含空格）: ";
    cin >> password;
    if (password.size() < 6) {
        ui::failure("密码太短，开户失败！");
        return false;
    }
    string again;
    cout << "再次输入密码: ";
    cin >> again;
    if (again != password) {
        ui::failure("两次输入不一致，开户失败！");
        return false;
    }
    return true;
}

// 开户（未登录自助）：录入档案 + 设置密码，档案与账号一起建立
// 开户：录入档案 + 设置密码，人员和账号一起写入文件
void PersonManager::registerAccount() {
    cout << "\n===== 开户 =====\n";
    cout << "1. 教师\n2. 行政人员\n3. 学生\n4. 普通工作者\n5. 研究生\n0. 返回\n";
    int choice = readInt("请选择档案类别: ");
    if (choice == 0) return;

    Person* p = inputPersonOfType(choice);
    if (p == NULL) {
        ui::failure("无效选择！");
        return;
    }
    if (findIndexById(p->getId()) != -1) {
        cout << "该编号已有档案，请直接登录，或联系管理员开通账号。\n";
        delete p;
        return;
    }
    if (accounts.exists(p->getId())) {
        ui::failure("该编号已被注册过账号，请更换编号！");
        delete p;
        return;
    }

    string password;
    if (!inputNewPassword(password)) {
        delete p;
        return;
    }

    people.push_back(p);
    // 档案和账号一起建立：先生成盐和散列，再写入两个数据文件
    accounts.create(p->getId(), password);  // 生成盐并保存散列
    ui::success("开户成功！请使用本人编号和密码登录。");
    autoSave();
}

// 管理员为已有档案开通账号
// 管理员为已有档案开通账号：档案必须存在且尚未注册
void PersonManager::provisionAccount() {
    cout << "\n===== 为已有档案开通账号 =====\n";
    if (people.empty()) {
        cout << "当前没有任何人员记录！\n";
        return;
    }
    string id;
    cout << "请输入要开通账号的工号或学号: ";
    cin >> id;
    if (findIndexById(id) == -1) {
        cout << "未找到该编号的档案，请先添加人员！\n";
        return;
    }
    if (accounts.exists(id)) {
        cout << "该编号已有登录账号！\n";
        return;
    }
    string password;
    if (!inputNewPassword(password)) return;
    accounts.create(id, password);
    cout << "账号已开通，编号 " << id << " 现在可以登录了。\n";
}

// 个人销户：验证密码后删除本人档案与账号
// 个人销户：确认后验证密码，删除本人档案与账号
void PersonManager::cancelSelfAccount(const string& id) {
    int idx = findIndexById(id);
    if (idx == -1) {
        cout << "未找到本人档案！\n";
        return;
    }
    string confirm;
    // 销户属于不可恢复操作，必须再次确认并验证当前密码
    cout << "销户将删除本人档案与登录账号，且不可恢复！确认？(y/n): ";
    cin >> confirm;
    if (confirm != "y" && confirm != "Y") {
        cout << "已取消销户。\n";
        return;
    }
    string pw;
    cout << "请输入密码确认: ";
    cin >> pw;
    if (!accounts.verify(id, pw)) {
        cout << "密码错误，销户失败！\n";
        return;
    }
    delete people[idx];
    people.erase(people.begin() + idx);
    accounts.remove(id);
    ui::success("销户完成，本人档案、账号已删除。");
    autoSave();
}

// 管理员菜单
// 管理员菜单循环：处理人员管理、账号管理和统计排序
void PersonManager::adminMenu(const string& adminId) {
    int choice = -1;
    do {
    // 管理员菜单主循环：每次操作后回到菜单，选择 0 退出登录
        ui::banner("管理员模式：" + adminId);


        cout << "   1. 添加人员\n";
        cout << "   2. 删除人员\n";
        cout << "   3. 修改人员\n";
        cout << "   4. 查询人员\n";
        cout << "   5. 显示全部人员\n";
        cout << "   6. 统计信息\n";
        cout << "   7. 按年龄排序\n";
        cout << "   8. 按工资排序\n";
        cout << "   9. 保存到文件\n";
        cout << "  10. 从文件加载\n";
        cout << "  11. 为已有档案开通账号\n";
        cout << "  12. 修改本账号密码\n";
        cout << "   0. 退出登录\n";
        cout << "========================================\n";
        choice = readInt("请选择操作: ");

        switch (choice) {
            case 1: addPerson(); break;
            case 2: deletePerson(); break;
            case 3: modifyPerson(); break;
            case 4: searchPerson(); break;
            case 5: displayAll(); break;
            case 6: statistics(); break;
            case 7: sortByAge(); break;
            case 8: sortBySalary(); break;
            case 9: saveToFile(kDataFile); break;
            case 10: loadFromFile(kDataFile); break;
            case 11: provisionAccount(); break;
            case 12: {
                string pw;
                if (inputNewPassword(pw)) {
                    accounts.changePassword(adminId, pw);
                    cout << "管理员密码已修改。\n";
                }
                break;
            }
            case 0: cout << "已退出登录。\n"; break;
            ui::failure("无效选择，请重新输入！");
        }
    } while (choice != 0);
}

// 个人菜单：登录后查看本人相关资料（题目要求 1）
// 个人菜单循环：查看本人资料、修改密码、销户
void PersonManager::personalMenu(const string& id) {
    int choice = -1;
    do {
    // 个人菜单主循环：只操作本人资料，选择 0 退出登录
        ui::banner("个人模式：" + id);


        cout << "   1. 查看本人资料\n";
        cout << "   2. 修改本人密码\n";
        cout << "   3. 本人销户\n";
        cout << "   0. 退出登录\n";
        cout << "========================================\n";
        choice = readInt("请选择操作: ");

        switch (choice) {
            case 1: {
                int idx = findIndexById(id);
                if (idx == -1) {
                    cout << "未找到本人档案，请联系管理员录入。\n";
                } else {
                    people[idx]->display();  // 多态：不同类别显示各自字段
                }
                break;
            }
            case 2: {
                string pw;
                if (inputNewPassword(pw)) {
                    accounts.changePassword(id, pw);
                    cout << "密码已修改。\n";
                }
                break;
            }
            case 3:
                cancelSelfAccount(id);
                return;  // 销户后回到登录界面
            case 0: cout << "已退出登录。\n"; break;
            ui::failure("无效选择，请重新输入！");
        }
    } while (choice != 0);
}

// 登录主菜单（题目要求 1：开户、销户、登陆）
// 登录主菜单：管理员登录、个人登录、开户、退出系统
void PersonManager::menu() {
    int choice = -1;
    do {
        ui::banner("学校人员信息管理系统（请登录）");


        cout << "   1. 管理员登录\n";
        cout << "   2. 个人登录\n";
        cout << "   3. 开户（录入档案并设置密码）\n";
        cout << "   0. 退出系统\n";
        cout << "========================================\n";
        choice = readInt("请选择操作: ");

        if (choice == 1) {
            string id, pw;
            cout << "管理员编号: ";
            cin >> id;
            cout << "密码: ";
            cin >> pw;
            if (accounts.verify(id, pw, true)) {
                ui::success("管理员登录成功！");
                adminMenu(id);
            } else {
                ui::failure("编号或密码错误，或账号不存在！");
            }
        } else if (choice == 2) {
            string id, pw;
            cout << "工号或学号: ";
            cin >> id;
            cout << "密码: ";
            cin >> pw;
            if (accounts.verify(id, pw)) {
                ui::success("登录成功！");
                personalMenu(id);
            } else {
                ui::failure("编号或密码错误，或账号不存在！");
            }
        } else if (choice == 3) {
            registerAccount();
        } else if (choice == 0) {
            cout << "感谢使用，再见！\n";
        } else {
            ui::failure("无效选择，请重新输入！");
        }
    } while (choice != 0);
}

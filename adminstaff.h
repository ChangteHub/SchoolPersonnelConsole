#ifndef ADMINSTAFF_H
#define ADMINSTAFF_H

#include "person.h"

// 行政人员类：在公共身份之外记录部门、职务和工资
class AdminStaff : public Person {
private:
    string department;  // 所属部门
    string position;    // 职务
    double salary;      // 工资

public:
    // 构造函数：默认形参支持不同场景的初始化
    AdminStaff(string id = "", string name = "", string gender = "",
               int age = 0, string phone = "", string department = "",
               string position = "", double salary = 0.0);
    virtual ~AdminStaff();

    // 访问器：读取部门、职务和工资
    string getDepartment() const { return department; }
    string getPosition() const { return position; }
    // 修改器：供录入和编辑功能更新字段
    void setDepartment(const string& v) { department = v; }
    void setPosition(const string& v) { position = v; }
    void setSalary(double s) { salary = s; }

    // 重写基类接口：类别为行政人员，工资参与教职工统计
    virtual string getType() const { return "行政人员"; }
    virtual double getSalary() const { return salary; }

    // 重写基类虚函数：录入、显示、表格行和文件保存
    virtual void input();
    virtual void display() const;
    virtual void displayRow() const;
    virtual void save(ostream& os) const;
};

#endif // ADMINSTAFF_H

#ifndef TEACHER_H
#define TEACHER_H

#include "person.h"

// 教师类：虚继承 Person，记录院系、职称和工资
class Teacher : virtual public Person {
private:
    string department;  // 所属院系
    string title;       // 职称
    double salary;      // 工资

public:
    // 构造函数：默认形参支持不同场景的初始化
    Teacher(string id = "", string name = "", string gender = "",
            int age = 0, string phone = "", string department = "",
            string title = "", double salary = 0.0);
    virtual ~Teacher();

    // 访问器：读取院系、职称和工资
    string getDepartment() const { return department; }
    string getTitle() const { return title; }
    // 修改器：供录入和编辑功能更新字段
    void setDepartment(const string& v) { department = v; }
    void setTitle(const string& v) { title = v; }
    void setSalary(double s) { salary = s; }

    // 重写基类接口：类别为教师，工资参与教职工统计
    virtual string getType() const { return "教师"; }
    virtual double getSalary() const { return salary; }

    // 重写基类虚函数：录入、显示、表格行和文件保存
    virtual void input();
    virtual void display() const;
    virtual void displayRow() const;
    virtual void save(ostream& os) const;
};

#endif // TEACHER_H

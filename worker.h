#ifndef WORKER_H
#define WORKER_H

#include "person.h"

// 普通工作者类：记录部门、岗位和工资，参与教职工工资统计
class Worker : public Person {
    // 工作者专属字段：部门、岗位和工资
    string department;
    string job;
    double salary;
public:
    // 构造函数：默认形参支持不同场景的初始化
    Worker(string id = "", string name = "", string gender = "", int age = 0,
           string phone = "", string department = "", string job = "", double salary = 0);
    ~Worker() override = default;
    // 访问器：读取部门、岗位和工资
    string getDepartment() const { return department; }
    string getJob() const { return job; }
    // 重写基类接口：类别为普通工作者，工资参与统计
    string getType() const override { return "普通工作者"; }
    double getSalary() const override { return salary; }
    // 重写基类虚函数：录入、显示、表格行和文件保存
    void input() override;
    void display() const override;
    void displayRow() const override;
    void save(ostream& os) const override;
};

#endif

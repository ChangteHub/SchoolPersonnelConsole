#ifndef GRADUATE_H
#define GRADUATE_H
#include "student.h"
#include "teacher.h"

// 研究生同时具备“教师授课身份”与“学生学籍身份”（实验八：多继承）。
// Teacher/Student 均以 virtual public 继承 Person，因此研究生只有一份人员身份，
// 由最派生类的构造函数直接初始化虚基类 Person。
class GraduateStudent : public Teacher, public Student {
    string researchDirection;
    string supervisor;

  public:
    GraduateStudent(string id = "", string name = "", string gender = "", int age = 0,
                    string phone = "", string department = "", string major = "",
                    string className = "", int admissionYear = 0, string researchDirection = "",
                    string supervisor = "");
    ~GraduateStudent() override = default;
    // 两个父类的同名虚函数在此重写，冲突由本类给出最终实现（实验九：多态）。
    string getType() const override { return "研究生"; }
    double getSalary() const override { return 0; }  // 学生不计工资
    // 两个父类各自带 department 字段，此处显式限定为 Student 的学院，消解名称二义性。
    string getDepartment() const { return Student::getDepartment(); }
    string getResearchDirection() const { return researchDirection; }
    string getSupervisor() const { return supervisor; }
    void input() override;
    void display() const override;
    void displayRow() const override;
    void save(ostream &os) const override;
};
#endif

#ifndef SCHOOL_ACADEMIC_H
#define SCHOOL_ACADEMIC_H
#include <string>
#include <utility>

// 函数模板：判断数值是否在闭区间内，年龄、成绩和工资校验共用同一份逻辑。
template <typename T> bool inRange(T value, T minValue, T maxValue) {
    return value >= minValue && value <= maxValue;
}

// 成绩用百分之一分的整数存储，避免浮点比较影响并列名次。
// 成绩类：保存学号与百分制整数成绩，支持排序和自增自减
class Grade {
    // 学生编号：同分时用于稳定排序
    std::string studentId;
    // 成绩（百分之一分）：9550 表示 95.50，避免浮点误差
    int hundredths;

  public:
    // 构造函数：保存学号与整数成绩
    Grade(std::string id, int score) : studentId(std::move(id)), hundredths(score) {}
    const std::string &getStudentId() const { return studentId; }
    int getHundredths() const { return hundredths; }
    // 比较运算符：成绩降序、同分学号升序，供 std::sort 使用
    bool operator<(const Grade &other) const {
        return hundredths != other.hundredths ? hundredths > other.hundredths
                                              : studentId < other.studentId;
    }
    // 前置 ++/--：成绩按 0.01 分调整，先修改自身再返回引用，可连续运算。
    Grade &operator++() {
        ++hundredths;
        return *this;
    }
    Grade &operator--() {
        --hundredths;
        return *this;
    }
    // 后置 ++/--：先保存调整前的副本，再修改自身；形参 int 仅用于区分前置。
    Grade operator++(int) {
        Grade before(*this);
        ++hundredths;
        return before;
    }
    Grade operator--(int) {
        Grade before(*this);
        --hundredths;
        return before;
    }
};
#endif

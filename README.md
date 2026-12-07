# 学校人员信息管理系统（控制台版）

纯 C++17 控制台程序，全部使用标准库，无第三方依赖。用于课程设计答辩演示，
与实验课代码风格一致。完整 Web 版（浏览器界面 + C++ HTTP 后端 + 文本文件存储，已部署上线）见公开仓库 https://github.com/ChangteHub/C-plusplus-work。

## 项目结构

| 文件 | 内容 |
| --- | --- |
| person.h / person.cpp | 人员抽象基类：编号、姓名、性别、年龄、电话，纯虚函数，静态存活计数，复制构造，友元输出运算符 |
| student.h / student.cpp | 学生类（本科生）：学院、专业、班级、入学年份 |
| teacher.h / teacher.cpp | 教师类：职称、部门、工资 |
| graduate.h / graduate.cpp | 研究生类：同时继承教师和学生（多继承 + 虚基类），新增研究方向、导师 |
| adminstaff.h / adminstaff.cpp | 行政人员类 |
| worker.h / worker.cpp | 普通工作者类 |
| academic.h | Grade 成绩类：operator< 排序、前置/后置 ++/-- 微调；inRange 函数模板 |
| utils.h | 输入工具：readInt / readDouble 带校验、split 字符串拆分 |
| console_ui.h | 简单可视化：ANSI 彩色菜单横幅、状态提示、人员构成文本柱状图，纯标准输出实现 |
| crypto.h / crypto.cpp | 纯 C++ 实现的 SHA-256 与口令散列（盐 + 2048 轮迭代），无第三方库 |
| account.h / account.cpp | 登录账号管理：map 存储、accounts.txt 持久化，密码只存盐和散列 |
| personmanager.h / personmanager.cpp | 登录控制（开户/销户/登录）+ 档案管理 + 文件自动持久化 |
| main.cpp | 主函数 |
| tests/test_models.cpp | 类结构测试：虚继承共享唯一 Person、静态计数、运算符与模板断言 |

## 登录与菜单

程序启动自动创建默认管理员 **admin / 123456**（请登录后修改密码）。

```
登录菜单：
  1. 管理员登录  → 档案增删改查、统计、排序、开通账号、改密码
  2. 个人登录    → 查看本人资料、修改密码、本人销户
  3. 开户        → 录入档案并设置密码（档案与账号一起建立）
  0. 退出系统
```

- 密码不少于 6 位，不能含空格；账号文件只保存盐与 SHA-256 散列
- 数据文件：`school_data.txt`（人员档案）+ `accounts.txt`（账号），
  启动自动加载，**增删改后自动保存**，无需手动操作
- 数据文件生成在程序运行目录（CLion 默认为 cmake-build-debug，
  可在运行配置中把工作目录设为项目根目录）
- 简单可视化：彩色菜单横幅、绿/红状态提示、统计页人员构成柱状图，
  基于 ANSI 转义序列（Windows 虚拟终端 + UTF-8 已在 main.cpp 自动开启）

## CLion 运行

1. File → Open 选择本目录（含 CMakeLists.txt 的文件夹）
2. 运行配置选 `school_system`；Run → Edit Configurations 勾选
   “在输出控制台中模拟终端”，否则菜单无法键盘输入
3. `test_models` 可单独运行，验证类结构不变量

## 命令行编译（可选）

```bash
g++ -std=c++17 -Wall -o school_system.exe main.cpp personmanager.cpp person.cpp \
    teacher.cpp adminstaff.cpp student.cpp worker.cpp graduate.cpp account.cpp crypto.cpp
```

## 实验课知识点对照

| 实验 | 运用位置 |
| --- | --- |
| 一 C++基础 | 引用、内联、默认形参、构造重载、枚举、结构体 |
| 二~四 类与对象 | 三种构造函数、析构、复制构造、组合与构造顺序 |
| 五 数据共享与保护 | 静态成员、常成员函数、友元函数、随机盐 |
| 六 数组指针字符串 | this 指针、new/delete 动态对象、vector、string |
| 七~八 继承与派生 | public 继承、多继承、虚基类、二义性消解 |
| 九 多态 | 虚函数、虚析构、纯虚函数抽象类、++/-- 运算符重载 |
| 十 流类库 | fstream 文本保存与读取（school_data.txt、accounts.txt） |
| 十一 模板泛型 | inRange 函数模板、vector/map 容器与迭代器 |

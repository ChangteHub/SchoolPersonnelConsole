#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <algorithm>
#include <iostream>
#include <string>

// 控制台简单可视化工具：ANSI 颜色、标题横幅、文本柱状图。
// 全部基于标准输出转义序列，不引入任何第三方库，也不引入 windows.h
// （避免与 utils.h 的 using namespace std 产生 std::byte 二义性）。
// ANSI 转义的开启放在 main.cpp 的 Windows 分支中，属于控制台的简单可视化。
// 控制台界面工具命名空间：颜色、横幅、状态提示和文本柱状图
namespace ui {

using std::cout;
using std::string;

const string RESET = "\033[0m";
const string RED = "\033[31m";
const string GREEN = "\033[32m";
const string YELLOW = "\033[33m";
const string CYAN = "\033[36m";
const string GREY = "\033[90m";
const string BOLD = "\033[1m";

// 给文本包裹 ANSI 颜色码，输出后恢复默认颜色
inline string paint(const string& text, const string& color) {
    return color + text + RESET;
}

// 中文占两个显示列的宽度估算
// 估算显示宽度：ASCII 占 1 列，中文等 UTF-8 多字节字符按 2 列计算
inline size_t displayWidth(const string& text) {
    size_t width = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char byte = static_cast<unsigned char>(text[i]);
        width += (byte >= 0x80) ? 2 : 1;
    }
    return width;
}

// 按显示宽度在右侧补空格，用于让中文标签对齐
inline string padRight(const string& text, size_t width) {
    size_t current = displayWidth(text);
    return current >= width ? text : text + string(width - current, ' ');
}

// 双线标题横幅，文字居中
// 输出居中的双线标题横幅
inline void banner(const string& title) {
    const int total = 44;
    int pad = (total - static_cast<int>(displayWidth(title))) / 2;
    if (pad < 1) pad = 1;
    cout << "\n" << paint(string(total, '='), CYAN) << "\n"
         << paint(string(pad, ' ') + title, BOLD + CYAN) << "\n"
         << paint(string(total, '='), CYAN) << "\n";
}

// 绿色成功提示：用于添加、修改、删除、登录成功
inline void success(const string& msg) { cout << paint("√ " + msg, GREEN) << "\n"; }
// 红色失败提示：用于校验失败、密码错误、权限不足
inline void failure(const string& msg) { cout << paint("× " + msg, RED) << "\n"; }
// 黄色提醒：用于默认管理员、注意事项等提示
inline void warn(const string& msg) { cout << paint("！ " + msg, YELLOW) << "\n"; }

// 文本柱状图：label 为类别名，count 为数量，maxCount 为最大数量
// 文本柱状图：实心块表示数量，底纹表示剩余长度，柱长按最大数量等比缩放
inline void bar(const string& label, int count, int maxCount, int width = 24) {
    const string block = "█";   // 实心方块（UTF-8）
    const string shade = "░";   // 空心底纹（UTF-8）
    int filled = maxCount > 0 ? count * width / maxCount : 0;
    if (count > 0 && filled == 0) filled = 1;
    string solid, empty;
    for (int i = 0; i < filled; ++i) solid += block;
    for (int i = 0; i < width - filled; ++i) empty += shade;
    cout << paint(padRight(label, 12), CYAN)
         << paint(solid, GREEN)
         << paint(empty, GREY)
         << ' ' << count << " 人\n";
}

}  // namespace ui

#endif  // CONSOLE_UI_H

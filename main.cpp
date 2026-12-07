// Windows 头文件必须最先引入，避免与 utils.h 的 using namespace std 产生 std::byte 冲突
#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

#include "personmanager.h"
#include "console_ui.h"
#include <cstdlib>

// 程序入口：初始化控制台编码与颜色支持，然后进入登录菜单
int main() {
#ifdef _WIN32
    // 设置控制台为 UTF-8 保证中文正常显示；开启 ANSI 转义支持（简单可视化）
    std::system("chcp 65001 > nul");
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(handle, &mode)) {
        SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif

    // 创建管理器：构造时自动加载数据文件并准备默认管理员
    PersonManager manager;
    // 进入登录主菜单；菜单返回即程序结束
    manager.menu();
    return 0;
}

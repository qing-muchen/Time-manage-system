#include "functions.h"
#include <iostream>
#ifdef _WIN32
#include <Windows.h>
#endif

using namespace std;

// 全局变量定义
vector<User> users;
vector<Task> tasks;
User* currentUser = nullptr;
int nextTaskId = 1;

int main() {
    // 设置控制台编码为UTF-8，解决中文乱码问题
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    
    cout << "======================================" << endl;
    cout << "       欢迎使用时间管理系统" << endl;
    cout << "======================================" << endl;
    
    // 系统启动时读取文件
    cout << "\n正在初始化系统..." << endl;
    loadUsers();
    loadTasks();
    
    // 显示主菜单
    showMainMenu();
    
    // 系统退出时保存数据
    cout << "\n正在保存数据..." << endl;
    saveUsers();
    saveTasks();
    
    return 0;
}

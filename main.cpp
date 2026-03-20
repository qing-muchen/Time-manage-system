#include "functions.h"
#include <iostream>

using namespace std;

// 全局变量定义
vector<User> users;
vector<Task> tasks;
User* currentUser = nullptr;
int nextTaskId = 1;

int main() {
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

#include "functions.h"
#include <iostream>

using namespace std;

// 用户登录
bool login() {
    string username, password;
    cout << "\n========== 用户登录 ==========" << endl;
    cout << "用户名：";
    cin >> username;
    cout << "密码：";
    cin >> password;
    
    for (auto& user : users) {
        if (user.username == username && user.password == password) {
            currentUser = &user;
            cout << "\n登录成功！欢迎，" << user.username << endl;
            return true;
        }
    }
    
    cout << "用户名或密码错误！" << endl;
    return false;
}

// 用户注册
void registerUser() {
    string username, password, userTypeStr;
    int userTypeChoice;
    
    cout << "\n========== 用户注册 ==========" << endl;
    cout << "请输入用户名：";
    cin >> username;
    
    // 检查用户名是否已存在
    for (const auto& user : users) {
        if (user.username == username) {
            cout << "该用户名已存在！" << endl;
            return;
        }
    }
    
    cout << "请输入密码：";
    cin >> password;
    
    cout << "选择用户类型：" << endl;
    cout << "1. 学生" << endl;
    cout << "2. 教师" << endl;
    cout << "请选择 (1-2): ";
    cin >> userTypeChoice;
    
    User newUser;
    newUser.username = username;
    newUser.password = password;
    newUser.userType = (userTypeChoice == 1) ? STUDENT : TEACHER;
    
    users.push_back(newUser);
    cout << "注册成功！请使用新账号登录。" << endl;
}

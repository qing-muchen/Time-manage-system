#include "functions.h"
#include <iostream>

using namespace std;

// 学生菜单
void showStudentMenu() {
    int choice;
    do {
        cout << "\n========== 学生时间管理系统 ==========" << endl;
        cout << "当前用户：" << currentUser->username << endl;
        cout << "1. 添加任务" << endl;
        cout << "2. 查看任务" << endl;
        cout << "3. 修改任务" << endl;
        cout << "4. 删除任务" << endl;
        cout << "5. 查看提醒" << endl;
        cout << "6. 学期分析" << endl;
        cout << "0. 退出登录" << endl;
        cout << "请选择 (0-6): ";
        cin >> choice;
        
        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: modifyTask(); break;
            case 4: deleteTask(); break;
            case 5: showReminders(); break;
            case 6: analyzeStudentPerformance(); break;
            case 0: cout << "退出登录" << endl; break;
            default: cout << "无效选择！" << endl;
        }
    } while (choice != 0);
}

// 教师菜单
void showTeacherMenu() {
    int choice;
    do {
        cout << "\n========== 教师时间管理系统 ==========" << endl;
        cout << "当前用户：" << currentUser->username << endl;
        cout << "1. 添加任务" << endl;
        cout << "2. 查看任务" << endl;
        cout << "3. 修改任务" << endl;
        cout << "4. 删除任务" << endl;
        cout << "5. 查看提醒" << endl;
        cout << "6. 学期分析" << endl;
        cout << "0. 退出登录" << endl;
        cout << "请选择 (0-6): ";
        cin >> choice;
        
        switch (choice) {
            case 1: addTask(); break;
            case 2: viewTasks(); break;
            case 3: modifyTask(); break;
            case 4: deleteTask(); break;
            case 5: showReminders(); break;
            case 6: analyzeTeacherPerformance(); break;
            case 0: cout << "退出登录" << endl; break;
            default: cout << "无效选择！" << endl;
        }
    } while (choice != 0);
}

// 主菜单
void showMainMenu() {
    int choice;
    do {
        cout << "\n========== 时间管理系统 ==========" << endl;
        cout << "1. 用户登录" << endl;
        cout << "2. 用户注册" << endl;
        cout << "0. 退出系统" << endl;
        cout << "请选择 (0-2): ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                if (login()) {
                    if (currentUser->userType == STUDENT) {
                        showStudentMenu();
                    } else {
                        showTeacherMenu();
                    }
                }
                break;
            case 2:
                registerUser();
                break;
            case 0:
                cout << "感谢使用，再见！" << endl;
                break;
            default:
                cout << "无效选择！" << endl;
        }
    } while (choice != 0);
}

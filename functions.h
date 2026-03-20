#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "types.h"
#include <vector>
#include <string>

// 全局变量声明
extern std::vector<User> users;
extern std::vector<Task> tasks;
extern User* currentUser;
extern int nextTaskId;

// 工具函数
std::string trim(const std::string& str);
std::string getCurrentDate();
std::string formatDate(int year, int month, int day);
bool parseDate(const std::string& dateStr, int& year, int& month, int& day);
int daysBetween(const std::string& date1, const std::string& date2);

// 文件操作函数
void loadUsers();
void saveUsers();
void loadTasks();
void saveTasks();

// 用户管理函数
bool login();
void registerUser();

// 任务管理函数
void addTask();
void viewTasks();
void modifyTask();
void deleteTask();
void showReminders();

// 分析功能函数
void analyzeStudentPerformance();
void analyzeTeacherPerformance();

// 菜单函数
void showStudentMenu();
void showTeacherMenu();
void showMainMenu();

#endif // FUNCTIONS_H

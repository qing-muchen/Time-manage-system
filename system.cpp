#include "functions.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <map>

using namespace std;

// 工具函数
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    return formatDate(1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday);
}

string formatDate(int year, int month, int day) {
    ostringstream oss;
    oss << setfill('0') << year << "-" 
        << setw(2) << month << "-" 
        << setw(2) << day;
    return oss.str();
}

bool parseDate(const string& dateStr, int& year, int& month, int& day) {
    sscanf(dateStr.c_str(), "%d-%d-%d", &year, &month, &day);
    return year > 0 && month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

int daysBetween(const string& date1, const string& date2) {
    int y1, m1, d1, y2, m2, d2;
    if (!parseDate(date1, y1, m1, d1) || !parseDate(date2, y2, m2, d2)) {
        return 0;
    }
    
    // 简化计算，假设每个月 30 天
    int days1 = y1 * 365 + m1 * 30 + d1;
    int days2 = y2 * 365 + m2 * 30 + d2;
    return abs(days2 - days1);
}

// 文件操作函数
void loadUsers() {
    ifstream file("User.txt");
    if (!file.is_open()) {
        cout << "警告：无法打开 User.txt 文件，将创建新文件" << endl;
        ofstream outFile("User.txt");
        outFile << "username,password,user_type" << endl;
        outFile.close();
        return;
    }
    
    string line;
    getline(file, line); // 跳过标题行
    
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        stringstream ss(line);
        string username, password, userType;
        
        getline(ss, username, ',');
        getline(ss, password, ',');
        getline(ss, userType, ',');
        
        User user;
        user.username = trim(username);
        user.password = trim(password);
        user.userType = (trim(userType) == "student") ? STUDENT : TEACHER;
        
        if (!user.username.empty()) {
            users.push_back(user);
        }
    }
    
    file.close();
    cout << "成功加载 " << users.size() << " 个用户" << endl;
}

void saveUsers() {
    ofstream file("User.txt");
    if (!file.is_open()) {
        cout << "错误：无法创建User.txt 文件" << endl;
        return;
    }
    
    file << "username,password,user_type" << endl;
    for (const auto& user : users) {
        file << user.username << "," << user.password << "," 
             << user.getUserTypeStr() << endl;
    }
    
    file.close();
    cout << "用户信息已保存" << endl;
}

void loadTasks() {
    ifstream file("List.txt");
    if (!file.is_open()) {
        cout << "警告：无法打开 List.txt 文件，将创建新文件" << endl;
        ofstream outFile("List.txt");
        outFile << "# 任务信息文件格式说明" << endl;
        outFile << "# task_id,task_name,task_type,user_type,status,create_date,due_date,description,is_recurring,recurring_type,sub_type" << endl;
        outFile.close();
        return;
    }
    
    string line;
    int maxId = 0;
    
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        stringstream ss(line);
        string token;
        vector<string> tokens;
        
        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }
        
        if (tokens.size() < 10) continue;
        
        Task task;
        task.taskId = stoi(tokens[0]);
        task.taskName = tokens[1];
        task.taskType = (stoi(tokens[2]) == 0) ? DAILY_TASK : ONE_TIME_TASK;
        task.userType = tokens[3];
        task.status = (TaskStatus)stoi(tokens[4]);
        task.createDate = tokens[5];
        task.dueDate = tokens[6];
        task.description = tokens[7];
        task.isRecurring = (stoi(tokens[8]) == 1);
        task.recurringType = (RecurringType)stoi(tokens[9]);
        task.subType = tokens.size() > 10 ? tokens[10] : "";
        
        tasks.push_back(task);
        if (task.taskId > maxId) maxId = task.taskId;
    }
    
    nextTaskId = maxId + 1;
    file.close();
    cout << "成功加载 " << tasks.size() << " 个任务" << endl;
}

void saveTasks() {
    ofstream file("List.txt");
    if (!file.is_open()) {
        cout << "错误：无法创建 List.txt 文件" << endl;
        return;
    }
    
    file << "# task_id,task_name,task_type,user_type,status,create_date,due_date,description,is_recurring,recurring_type,sub_type" << endl;
    
    for (const auto& task : tasks) {
        file << task.taskId << ","
             << task.taskName << ","
             << task.taskType << ","
             << task.userType << ","
             << task.status << ","
             << task.createDate << ","
             << task.dueDate << ","
             << task.description << ","
             << (task.isRecurring ? 1 : 0) << ","
             << task.recurringType << ","
             << task.subType << endl;
    }
    
    file.close();
    cout << "任务信息已保存" << endl;
}

// 用户管理函数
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
    saveUsers(); // 注册成功后立即保存用户信息
    cout << "注册成功！请使用新账号登录。" << endl;
}

// 任务管理函数
void showReminders() {
    cout << "\n========== 任务提醒 ==========" << endl;
    string today = getCurrentDate();
    int reminderCount = 0;
    
    for (const auto& task : tasks) {
        // 只处理当前用户的任务
        if ((currentUser->userType == STUDENT && task.userType != "student") ||
            (currentUser->userType == TEACHER && task.userType != "teacher")) {
            continue;
        }
        
        // 只提醒未完成的任务
        if (task.status == PENDING || task.status == IN_PROGRESS) {
            int daysLeft = daysBetween(today, task.dueDate);
            
            // 根据任务类型进行提醒
            if (task.taskType == ONE_TIME_TASK) {
                // 一次性任务：截止前 7 天开始提醒
                if (daysLeft <= 7 && daysLeft >= 0) {
                    cout << "【提醒】任务 \"" << task.taskName << "\" 还有 " 
                         << daysLeft << " 天截止！" << endl;
                    cout << "描述：" << task.description << endl;
                    cout << "截止时间：" << task.dueDate << endl << endl;
                    reminderCount++;
                } else if (daysLeft < 0) {
                    cout << "【紧急】任务 \"" << task.taskName << "\" 已过期 " 
                         << -daysLeft << " 天！" << endl << endl;
                    reminderCount++;
                }
            } else {
                // 日常性任务：提前 1 天提醒
                if (daysLeft == 1) {
                    cout << "【提醒】明天有任务 \"" << task.taskName << "\"" << endl;
                    cout << "描述：" << task.description << endl << endl;
                    reminderCount++;
                }
            }
            
            // 周期性任务提醒
            if (task.isRecurring && task.status == PENDING) {
                if (task.recurringType == WEEKLY) {
                    cout << "【周期提醒】本周有待完成的任务：" << task.taskName << endl;
                    reminderCount++;
                }
            }
        }
    }
    
    if (reminderCount == 0) {
        cout << "暂无需要提醒的任务" << endl;
    }
}

void addTask() {
    Task newTask;
    newTask.taskId = nextTaskId++;
    newTask.createDate = getCurrentDate();
    newTask.userType = currentUser->getUserTypeStr();
    
    cout << "\n========== 添加任务 ==========" << endl;
    cout << "任务名称：";
    cin.ignore();
    getline(cin, newTask.taskName);
    
    cout << "任务类型：" << endl;
    cout << "1. 日常性任务" << endl;
    cout << "2. 一次性任务" << endl;
    cout << "请选择 (1-2): ";
    int typeChoice;
    cin >> typeChoice;
    newTask.taskType = (typeChoice == 1) ? DAILY_TASK : ONE_TIME_TASK;
    
    cout << "截止日期 (YYYY-MM-DD): ";
    cin >> newTask.dueDate;
    
    cout << "任务描述：";
    cin.ignore();
    getline(cin, newTask.description);
    
    cout << "是否为周期性任务：" << endl;
    cout << "1. 是" << endl;
    cout << "2. 否" << endl;
    cout << "请选择 (1-2): ";
    int recurringChoice;
    cin >> recurringChoice;
    newTask.isRecurring = (recurringChoice == 1);
    
    if (newTask.isRecurring) {
        cout << "周期类型：" << endl;
        cout << "1. 每天" << endl;
        cout << "2. 每周" << endl;
        cout << "3. 每月" << endl;
        cout << "请选择 (1-3): ";
        int recurringTypeChoice;
        cin >> recurringTypeChoice;
        newTask.recurringType = (RecurringType)recurringTypeChoice;
    } else {
        newTask.recurringType = NONE;
    }
    
    // 设置子类型
    if (currentUser->userType == STUDENT) {
        cout << "课程/任务类型（如：理论课、实验课、考试、作业等）: ";
        cin.ignore();
        getline(cin, newTask.subType);
    } else {
        cout << "任务类型：" << endl;
        cout << "1. 科研任务（论文、科研项目申请、指导研究生）" << endl;
        cout << "2. 教学任务（备课、答疑、出试卷、排考场）" << endl;
        cout << "3. 其他任务（行政工作、班主任工作）" << endl;
        cout << "请选择 (1-3): ";
        int subTypeChoice;
        cin >> subTypeChoice;
        switch (subTypeChoice) {
            case 1: newTask.subType = "科研任务"; break;
            case 2: newTask.subType = "教学任务"; break;
            case 3: newTask.subType = "其他任务"; break;
            default: newTask.subType = "未分类";
        }
    }
    
    newTask.status = PENDING;
    tasks.push_back(newTask);
    cout << "\n任务添加成功！" << endl;
}

void viewTasks() {
    cout << "\n========== 任务列表 ==========" << endl;
    
    int filterChoice;
    cout << "筛选选项：" << endl;
    cout << "1. 显示所有任务" << endl;
    cout << "2. 只显示未完成的任务" << endl;
    cout << "3. 按状态筛选" << endl;
    cout << "请选择 (1-3): ";
    cin >> filterChoice;
    
    TaskStatus filterStatus = PENDING;
    if (filterChoice == 3) {
        cout << "选择状态：" << endl;
        cout << "1. 未处理" << endl;
        cout << "2. 正在处理" << endl;
        cout << "3. 已经处理" << endl;
        cout << "4. 需要返工" << endl;
        cout << "请选择 (1-4): ";
        int statusChoice;
        cin >> statusChoice;
        filterStatus = (TaskStatus)(statusChoice - 1);
    }
    
    bool found = false;
    string userTypeFilter = currentUser->getUserTypeStr();
    
    cout << "\n任务列表：" << endl;
    cout << "ID\t名称\t类型\t状态\t截止日期\t描述" << endl;
    cout << "--------------------------------------------------------------" << endl;
    
    for (const auto& task : tasks) {
        if (task.userType != userTypeFilter) continue;
        
        bool show = false;
        if (filterChoice == 1) show = true;
        else if (filterChoice == 2 && task.status != COMPLETED) show = true;
        else if (filterChoice == 3 && task.status == filterStatus) show = true;
        
        if (show) {
            cout << task.taskId << "\t" 
                 << task.taskName << "\t"
                 << task.getTaskTypeStr() << "\t"
                 << task.getStatusStr() << "\t"
                 << task.dueDate << "\t"
                 << task.description << endl;
            found = true;
        }
    }
    
    if (!found) {
        cout << "没有找到符合条件的任务" << endl;
    }
}

void modifyTask() {
    int taskId;
    cout << "\n========== 修改任务 ==========" << endl;
    cout << "请输入要修改的任务 ID: ";
    cin >> taskId;
    
    string userTypeFilter = currentUser->getUserTypeStr();
    
    for (auto& task : tasks) {
        if (task.taskId == taskId && task.userType == userTypeFilter) {
            cout << "找到任务：" << task.taskName << endl;
            cout << "当前状态：" << task.getStatusStr() << endl;
            
            cout << "\n选择新的状态：" << endl;
            cout << "1. 未处理" << endl;
            cout << "2. 正在处理" << endl;
            cout << "3. 已经处理" << endl;
            cout << "4. 需要返工" << endl;
            cout << "请选择 (1-4): ";
            int statusChoice;
            cin >> statusChoice;
            task.status = (TaskStatus)(statusChoice - 1);
            
            cout << "是否需要修改描述？(1-是，其他 - 否): ";
            int modifyDesc;
            cin >> modifyDesc;
            if (modifyDesc == 1) {
                cin.ignore();
                cout << "新的描述：";
                getline(cin, task.description);
            }
            
            cout << "任务修改成功！" << endl;
            return;
        }
    }
    
    cout << "未找到该任务或无权修改！" << endl;
}

void deleteTask() {
    int taskId;
    cout << "\n========== 删除任务 ==========" << endl;
    cout << "请输入要删除的任务 ID: ";
    cin >> taskId;
    
    string userTypeFilter = currentUser->getUserTypeStr();
    
    for (auto it = tasks.begin(); it != tasks.end(); ++it) {
        if (it->taskId == taskId && it->userType == userTypeFilter) {
            cout << "确定要删除任务 \"" << it->taskName << "\" 吗? (1-是，其他 - 否): ";
            int confirm;
            cin >> confirm;
            
            if (confirm == 1) {
                tasks.erase(it);
                cout << "任务删除成功！" << endl;
            }
            return;
        }
    }
    
    cout << "未找到该任务或无权删除！" << endl;
}

// 分析功能函数
void analyzeStudentPerformance() {
    cout << "\n========== 学期任务完成情况分析 ==========" << endl;
    
    int totalTasks = 0;
    int completedTasks = 0;
    int pendingTasks = 0;
    int inProgressTasks = 0;
    int reworkTasks = 0;
    
    map<string, int> taskTypeStats;
    string userTypeFilter = currentUser->getUserTypeStr();
    
    for (const auto& task : tasks) {
        if (task.userType != userTypeFilter) continue;
        
        totalTasks++;
        taskTypeStats[task.subType]++;
        
        switch (task.status) {
            case COMPLETED: completedTasks++; break;
            case PENDING: pendingTasks++; break;
            case IN_PROGRESS: inProgressTasks++; break;
            case NEEDS_REWORK: reworkTasks++; break;
        }
    }
    
    cout << "总任务数：" << totalTasks << endl;
    cout << "已完成：" << completedTasks << endl;
    cout << "未完成：" << pendingTasks << endl;
    cout << "进行中：" << inProgressTasks << endl;
    cout << "需返工：" << reworkTasks << endl;
    
    if (totalTasks > 0) {
        double completionRate = (double)completedTasks / totalTasks * 100;
        cout << "\n完成率：" << fixed << setprecision(2) << completionRate << "%" << endl;
    }
    
    cout << "\n各类型任务分布：" << endl;
    for (const auto& pair : taskTypeStats) {
        cout << pair.first << ": " << pair.second << " 个" << endl;
    }
}

void analyzeTeacherPerformance() {
    cout << "\n========== 学期任务完成情况分析 ==========" << endl;
    
    int totalTasks = 0;
    int completedTasks = 0;
    int pendingTasks = 0;
    int inProgressTasks = 0;
    int reworkTasks = 0;
    
    map<string, int> taskTypeStats;
    string userTypeFilter = currentUser->getUserTypeStr();
    
    for (const auto& task : tasks) {
        if (task.userType != userTypeFilter) continue;
        
        totalTasks++;
        taskTypeStats[task.subType]++;
        
        switch (task.status) {
            case COMPLETED: completedTasks++; break;
            case PENDING: pendingTasks++; break;
            case IN_PROGRESS: inProgressTasks++; break;
            case NEEDS_REWORK: reworkTasks++; break;
        }
    }
    
    cout << "总任务数：" << totalTasks << endl;
    cout << "已完成：" << completedTasks << endl;
    cout << "未完成：" << pendingTasks << endl;
    cout << "进行中：" << inProgressTasks << endl;
    cout << "需返工：" << reworkTasks << endl;
    
    if (totalTasks > 0) {
        double completionRate = (double)completedTasks / totalTasks * 100;
        cout << "\n完成率：" << fixed << setprecision(2) << completionRate << "%" << endl;
        
        // 任务重要性分析
        cout << "\n任务类型分布：" << endl;
        for (const auto& pair : taskTypeStats) {
            cout << pair.first << ": " << pair.second << " 个" << endl;
        }
        
        // 工作生活平衡建议
        int workTasks = taskTypeStats["科研任务"] + taskTypeStats["教学任务"];
        int otherTasks = taskTypeStats["其他任务"];
        
        cout << "\n【工作生活平衡建议】" << endl;
        if (workTasks > otherTasks * 2) {
            cout << "提示：工作任务较多，注意适当休息和平衡生活！" << endl;
        } else if (pendingTasks > 5) {
            cout << "提示：有待完成任务 " << pendingTasks << " 个，建议优先处理重要紧急的任务！" << endl;
        } else {
            cout << "目前任务安排较为合理，继续保持！" << endl;
        }
    }
}

// 菜单函数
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

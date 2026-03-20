#include "functions.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

// 去除空格
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

// 获取当前日期
string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    return formatDate(1900 + ltm->tm_year, 1 + ltm->tm_mon, ltm->tm_mday);
}

// 格式化日期
string formatDate(int year, int month, int day) {
    ostringstream oss;
    oss << setfill('0') << year << "-" 
        << setw(2) << month << "-" 
        << setw(2) << day;
    return oss.str();
}

// 解析日期
bool parseDate(const string& dateStr, int& year, int& month, int& day) {
    sscanf(dateStr.c_str(), "%d-%d-%d", &year, &month, &day);
    return year > 0 && month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

// 计算两个日期之间的天数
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

// 加载用户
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

// 保存用户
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

// 加载任务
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

// 保存任务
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

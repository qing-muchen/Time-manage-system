#include "functions.h"
#include <iostream>

using namespace std;

// 显示提醒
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

// 添加任务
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

// 查看任务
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

// 修改任务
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

// 删除任务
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

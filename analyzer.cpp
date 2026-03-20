#include "functions.h"
#include <iostream>
#include <map>
#include <iomanip>

using namespace std;

// 分析表现（学生版）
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

// 分析表现（教师版）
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

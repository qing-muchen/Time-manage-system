#ifndef TYPES_H
#define TYPES_H

#include <string>

// 任务状态枚举
enum TaskStatus {
    PENDING = 0,      // 未处理
    IN_PROGRESS = 1,  // 正在处理
    COMPLETED = 2,    // 已经处理
    NEEDS_REWORK = 3  // 需要返工
};

// 任务类型
enum TaskType {
    DAILY_TASK = 0,   // 日常性任务
    ONE_TIME_TASK = 1 // 一次性任务
};

// 用户类型
enum UserType {
    STUDENT = 0,
    TEACHER = 1
};

// 周期类型
enum RecurringType {
    NONE = 0,     // 非周期性
    DAILY = 1,    // 每天
    WEEKLY = 2,   // 每周
    MONTHLY = 3   // 每月
};

// 用户结构体
struct User {
    std::string username;
    std::string password;
    UserType userType;
    
    std::string getUserTypeStr() const {
        return userType == STUDENT ? "student" : "teacher";
    }
};

// 任务结构体
struct Task {
    int taskId;
    std::string taskName;
    std::string userType;  // student 或 teacher
    TaskStatus status;
    std::string createDate;
    std::string dueDate;
    std::string description;
    bool isRecurring;
    RecurringType recurringType;
    TaskType taskType;
    std::string subType;   // 子类型（学生的课程类型/教师的任务类型）
    
    // 获取状态字符串
    std::string getStatusStr() const {
        switch (status) {
            case PENDING: return "未处理";
            case IN_PROGRESS: return "正在处理";
            case COMPLETED: return "已经处理";
            case NEEDS_REWORK: return "需要返工";
            default: return "未知";
        }
    }
    
    // 获取任务类型字符串
    std::string getTaskTypeStr() const {
        return taskType == DAILY_TASK ? "日常性任务" : "一次性任务";
    }
    
    // 获取周期类型字符串
    std::string getRecurringTypeStr() const {
        if (!isRecurring) return "非周期性";
        switch (recurringType) {
            case DAILY: return "每天";
            case WEEKLY: return "每周";
            case MONTHLY: return "每月";
            default: return "未知";
        }
    }
};

#endif // TYPES_H

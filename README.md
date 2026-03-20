# 时间管理系统

一个基于 C++ 的命令行时间管理系统，支持学生和教师两种用户类型，帮助管理学习和工作任务。

## 项目结构

```
Time_manage_system/
├── types.h              # 数据结构和枚举定义
├── functions.h          # 函数声明和全局变量声明
├── file_handler.cpp     # 文件读写操作实现
├── user_manager.cpp     # 用户登录注册功能实现
├── task_manager.cpp     # 任务管理功能实现（增删改查、提醒）
├── analyzer.cpp         # 任务分析功能实现
├── menu.cpp             # 菜单界面实现
├── main.cpp             # 主程序入口
├── Makefile             # 编译配置文件
├── User.txt             # 用户信息存储文件
├── List.txt             # 任务信息存储文件
└── .gitignore           # Git 忽略文件配置
```

## 功能特性

### 学生用户功能
- ✅ 任务信息管理（新增、查看、修改、删除）
- ✅ 任务状态跟踪（未处理、正在处理、已经处理、需要返工）
- ✅ 任务分类（日常性任务、一次性任务）
- ✅ 智能提醒系统
  - 考试前周期性提醒
  - 课程前一天提醒
  - 作业和项目截止日期提醒
- ✅ 学期任务完成情况分析

### 教师用户功能
- ✅ 任务信息管理（新增、查看、修改、删除）
- ✅ 任务分类管理
  - 科研任务（论文、科研项目申请、指导研究生）
  - 教学任务（备课、答疑、出试卷、排考场）
  - 其他任务（行政工作、班主任工作）
- ✅ 智能提醒系统
  - 实习流程提醒
  - 任务重要性排序
  - 工作生活平衡建议
- ✅ 学期任务完成情况分析

## 编译方法

### Windows (使用 MinGW)
```bash
# 使用 Makefile
mingw32-make -f Makefile

# 或手动编译
g++ -c file_handler.cpp
g++ -c user_manager.cpp
g++ -c task_manager.cpp
g++ -c analyzer.cpp
g++ -c menu.cpp
g++ -c main.cpp
g++ -o time_management_system.exe file_handler.o user_manager.o task_manager.o analyzer.o menu.o main.o
```

### Linux / macOS
```bash
make
```

## 运行方法

```bash
# Windows
time_management_system.exe

# Linux / macOS
./time_management_system
```

## 使用说明

### 默认账号
系统预置了两个测试账号：
- 学生账号：student1 / 123456
- 教师账号：teacher1 / 123456

### 操作流程
1. 运行程序后选择"用户登录"
2. 输入用户名和密码
3. 根据提示进行任务管理操作
4. 退出系统时会自动保存所有数据

### 数据文件格式

**User.txt** - 用户信息文件
```
username,password,user_type
student1,123456,student
teacher1,123456,teacher
```

**List.txt** - 任务信息文件
```
task_id,task_name,task_type,user_type,status,create_date,due_date,description,is_recurring,recurring_type,sub_type
1,数据结构考试，1,student,0,2026-03-01,2026-07-15,期末考试复习，0,0，考试
```

## 技术特点

- **模块化设计**：采用多文件结构，职责清晰
- **数据持久化**：使用文本文件存储数据，系统启动时读取，退出时保存
- **面向对象**：使用结构体组织数据和函数
- **跨平台**：支持 Windows、Linux、macOS

## 开发环境

- 编译器：G++ (MinGW / GCC)
- C++ 标准：C++11
- 构建工具：Make

## 作者

- Username: qing-muchen
- Email: 740039061@qq.com

## 许可证

本项目仅供学习交流使用

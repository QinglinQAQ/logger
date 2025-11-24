#ifndef TASK_H
#define TASK_H

#include <string>
#include <sstream>
#include <iomanip>

struct Task{
    int id; // 任务ID
    std::string description; // 任务描述
    int priority; // 任务优先级 1.高 2.中 3.低
    std::string due_date; // 截止日期 YYYY-MM-DD
    
    std::string toString() const{
        std::ostringstream oss;
        oss <<"[Task ID: " << id << "] "
            << "Description: " << description << ", "
            << "Priority: " << priority << ", "
            << "Due Date: " << due_date;
        return oss.str();
    }
};

#endif // TASK_H
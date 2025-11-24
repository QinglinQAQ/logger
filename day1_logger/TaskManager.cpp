#include "TaskManager.h"
#include "Logger.h"
#include <iostream>

TaskManager::TaskManager():nextID_(1){
    loadTasks();
}

void TaskManager::addTask(const std::string& description, int priority, const std::string& dueDate){
    Task task;
    task.id = nextID_++;
    task.description = description;
    task.priority = priority;
    task.due_date = dueDate;
    tasks_.push_back(task);
    Logger::getInstance().log("添加任务: " + task.toString());
    saveTasks();
}

void TaskManager::deleteTask(int id){
    auto it = std::find_if(tasks_.begin(), tasks_.end(), [id](const Task& t){
        return t.id == id;
    });
    if(it !=tasks_.end()){
        Logger::getInstance().log("删除任务: " + it->toString());
        tasks_.erase(it);
        saveTasks();
    }else{
        std::cout<<"任务ID " << id << " 未找到！" << std::endl;
    }
}

void TaskManager::updateTask(int id, const std::string& description, int priority, const std::string& dueDate){
    auto it = std::find_if(tasks_.begin(), tasks_.end(), [id](const Task& t){
        return t.id == id;
    });
    if(it != tasks_.end()){
        Logger::getInstance().log("更新任务前: " + it->toString());
        it->description = description;
        it->priority = priority;
        it->due_date = dueDate;
        Logger::getInstance().log("更新任务后: " + it->toString());
        saveTasks();
        return;
    }
    std::cout << "任务ID " << id << " 未找到！" << std::endl;
}

void TaskManager::listTasks(int sortBy)const{
    std::vector<Task> sortedTasks = tasks_;
    if(sortBy == 1){
        std::sort(sortedTasks.begin(), sortedTasks.end(), compareByPriority);
    }else if(sortBy == 2){
        std::sort(sortedTasks.begin(), sortedTasks.end(), compareByDueDate);
    }else{
        std::sort(sortedTasks.begin(), sortedTasks.end(), [](const Task& a, const Task& b){
            return a.id < b.id;
        });
    }
    for(const auto& task : sortedTasks){
        std::cout << task.toString() << std::endl;
    }
}

void TaskManager::loadTasks(){
    std::ifstream infile("tasks.txt");
    if(!infile.is_open()){
        Logger::getInstance().log("任务文件不存在，初始化新任务列表。");
        return; // 文件不存在则返回
    }
    std::string line;
    while(std::getline(infile, line)){
        std::istringstream iss(line);
        Task task;
        char comma; // 用于读取逗号
        iss >> task.id>> comma;
        std::getline(iss, task.description, ',');
        iss >> task.priority >> comma;
        iss >> task.due_date;
        tasks_.push_back(task);
        if(task.id >= nextID_){
            nextID_ = task.id + 1;
        }
    }
    infile.close();
    Logger::getInstance().log("加载任务文件，任务数量: " + std::to_string(tasks_.size()));
}

void TaskManager::saveTasks() const{
    std:: ofstream outfile("tasks.txt");
    if(!outfile.is_open()){
        Logger::getInstance().log("无法打开任务文件进行保存！");
        return;
    }
    for(const auto& task : tasks_){
        outfile << task.id << "," << task.description << "," << task.priority << "," << task.due_date << std::endl;
    }
    outfile.close();
    Logger::getInstance().log("保存任务文件，任务数量: " + std::to_string(tasks_.size()));
}

bool TaskManager::compareByPriority(const Task& a, const Task& b){
    return a.priority < b.priority; // 数值越小优先级越高
}

bool TaskManager::compareByDueDate(const Task& a, const Task& b){
    return a.due_date < b.due_date; // 字符串比较即可
}
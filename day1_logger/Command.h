#ifndef COMMAND_H
#define COMMAND_H

#include <string>

class CommandBase{
public:
    virtual void execute(const std::string& args) = 0; // 纯虚函数, 需要在派生类中实现
};

// CRTP 模板基类
template<typename Derived>
class Command:public CommandBase{
public:
    void execute(const std::string& args)override{
        static_cast<Derived*>(this)->executeImpl(args); // 调用派生类的实现
    }
};

#include "TaskManager.h"
#include "Logger.h"
#include <iostream>

class AddCommand : public Command<AddCommand>{
public:
    AddCommand(TaskManager& manager):taskManager_(manager){}
    void executeImpl(const std::string& args){
        size_t pos_1 = args.find(',');
        size_t pos_2 = args.find(',', pos_1 + 1);
        if(pos_1 == std::string::npos || pos_2 == std::string::npos){
            std::cout<<"添加命令格式错误,正确格式:add description,priority,dueDate"<<std::endl;
            return;
        }
        std::string description = args.substr(0, pos_1);
        int priority = std::stoi(args.substr(pos_1 + 1, pos_2 - pos_1 - 1));
        std::string dueDate = args.substr(pos_2 + 1);
        taskManager_.addTask(description, priority, dueDate);
        std::cout<<"任务添加成功！"<<std::endl;
    }

private:
    TaskManager& taskManager_;
};

class DeleteCommand : public Command<DeleteCommand>{
public:
    DeleteCommand(TaskManager& manager):taskManager_(manager){}
    void executeImpl(const std::string& args){
        try{
            size_t pos;
            int id = std::stoi(args, &pos);
            if(pos != args.length()){
                std::cout<<"删除命令格式错误,正确格式:delete id"<<std::endl;
                return;
            }
            taskManager_.deleteTask(id);
            std::cout<<"任务删除成功！"<<std::endl;
        }catch(const std::invalid_argument& e){
            std::cout<<"删除命令格式错误,正确格式:delete id"<<std::endl;
        }catch(const std::out_of_range& e){
            std::cout<<"任务ID超出范围！请使用有效的任务ID"<<std::endl;
        }
    }
private:
    TaskManager& taskManager_;
};

class ListCommand : public Command<ListCommand>{
public:
    ListCommand(TaskManager& manager):taskManager_(manager){}
    void executeImpl(const std::string& args){ // args 可选参数: 排序方式 - 0-ID,1-优先级,2-截止日期
        int sortBy = 0; // 默认按ID排序
        if(!args.empty()){
            try{
                size_t pos;
                sortBy = std::stoi(args, &pos);
                if(pos != args.length() || (sortBy < 0 || sortBy > 2)){
                    std::cout<<"列出命令格式错误,正确格式:list [sortBy], sortBy: 0-ID,1-优先级,2-截止日期"<<std::endl;
                    return;
                }
            }catch(const std::invalid_argument& e){
                std::cout<<"列出命令格式错误,正确格式:list [sortBy], sortBy: 0-ID,1-优先级,2-截止日期"<<std::endl;
                return;
            }catch(const std::out_of_range& e){
                std::cout<<"排序选项超出范围！请使用有效的排序选项"<<std::endl;
                return;
            }
        }
        taskManager_.listTasks(sortBy);
    }

private:
    TaskManager& taskManager_;
};

class UpdateCommand : public Command<UpdateCommand>{
public:
    UpdateCommand(TaskManager& manager):taskManager_(manager){}
    void executeImpl(const std::string& args){
        size_t pos_1 = args.find(',');
        size_t pos_2 = args.find(',', pos_1 + 1);
        size_t pos_3 = args.find(',', pos_2 + 1);
        if(pos_1 == std::string::npos || pos_2 == std::string::npos || pos_3 == std::string::npos){
            std::cout<<"更新命令格式错误,正确格式:update id,description,priority,dueDate"<<std::endl;
            return;
        }
        int id = std::stoi(args.substr(0, pos_1));
        std::string description = args.substr(pos_1 + 1, pos_2 - pos_1 - 1);
        int priority = std::stoi(args.substr(pos_2 + 1, pos_3 - pos_2 - 1));
        std::string dueDate = args.substr(pos_3 + 1);
        taskManager_.updateTask(id, description, priority, dueDate);
        std::cout<<"任务更新成功！"<<std::endl;
    }
private:
    TaskManager& taskManager_;
};

#endif // COMMAND_H
#include<queue>
#include<string>
#include<iostream>
#include<mutex>
#include <queue>
#include <string>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <fstream>
#include <atomic>
#include <sstream>
#include <vector>
#include <stdexcept>


// Helper function to convert various types to string
template<typename T>
std::string to_string_helper(T&& arg){
    std::ostringstream oss;
    oss<<std::forward<T>(arg);
    return oss.str();
}
// 线程安全的日志队列
class LogQue{
private:
    std::queue<std::string> queue_;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool is_shutdown_ = false;
public:
    void push(const std::string& msg){
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(msg);
        cv_.notify_one(); // 通知等待的线程
    }

    bool pop(std::string& msg){
        std::unique_lock<std::mutex> lock(mutex_);
        while(queue_.empty() && !is_shutdown_){
            cv_.wait(lock); // 等待新消息到来
        }
        if(is_shutdown_ && queue_.empty()){
            return false; // 队列已关闭且为空
        }
        msg = queue_.front();
        queue_.pop();
        return true;
    }
    void shutdown(){
        std::lock_guard<std::mutex> lock(mutex_);
        is_shutdown_ = true;
        cv_.notify_all(); // 通知所有等待的线程
    }

};

class Logger{
public:
    Logger(const std::string& filename): log_file_(filename, std::ios::out | std::ios::app), exit_flag_(false){
        if(!log_file_.is_open()){
            throw std::runtime_error("Failed to open log file");
        }
        worker_thread_ = std::thread(&Logger::processQueue, this); // 启动日志处理线程
    }
    ~Logger(){
        log_queue_.shutdown(); // 关闭日志队列
        if(worker_thread_.joinable()){
            worker_thread_.join(); // 等待线程结束
        }
        if(log_file_.is_open()){
            log_file_.close(); // 关闭日志文件
        }
    }
    template<typename... Args>
    void log(const std::string& format, Args&&... args){
        log_queue_.push(formateMsg(format, std::forward<Args>(args)...)); // 将格式化后的消息推入日志队列
    }

private:
    LogQue log_queue_; // 线程安全的日志队列
    std::thread worker_thread_; // 日志处理线程
    std::atomic<bool> exit_flag_; // 标志日志系统是否运行
    std::ofstream log_file_; // 日志文件输出流

    void processQueue(){
        std::string msg;
        while(exit_flag_ || log_queue_.pop(msg)){
            if(!msg.empty()){
                log_file_ << msg << std::endl; // 写入日志文件
            }
        }
    }

    template<typename... Args>
    std::string formateMsg(const std::string& format, Args&&... args){
        std::vector<std::string> arg_strings = {to_string_helper(std::forward<Args>(args))...};
        std::ostringstream oss; // 使用ostringstream来构建最终的日志消息
        size_t arg_index = 0;
        size_t pos = 0;
        size_t placeholder = format.find("{}", pos);

        // 替换所有的占位符
        while(placeholder != std::string::npos){
            oss << format.substr(pos, placeholder - pos); // substr{} -> substr
            if(arg_index < arg_strings.size()){
                oss << arg_strings[arg_index++];
            } else {
                oss << "{}"; // 如果参数不足，保留占位符
            }
            pos = placeholder + 2; // 移动到下一个位置
            placeholder = format.find("{}", pos); // 查找下一个占位符
        }
        oss << format.substr(pos); // 添加剩余部分
        while(arg_index < arg_strings.size()){
            oss << arg_strings[arg_index++]; // 追加多余的参数
        }
        return oss.str();
    }
};

int main(){
    try{
            Logger logger("log.txt");
            logger.log("starting the logger...");
            logger.log("This is a test log with number: {} and string: {}", 42, "Hello World");
            logger.log("Another log entry without extra args");
            std::this_thread::sleep_for(std::chrono::seconds(1)); // 等待日志线程处理完
    }catch(const std::exception& e){
            std::cerr << "Logger initialization failed: " << e.what() << std::endl;
    }
    return 0;
}
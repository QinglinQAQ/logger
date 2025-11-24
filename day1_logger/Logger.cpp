#include "Logger.h"
#include <iostream>
#include <chrono> // For sleep
#include <ctime>

Logger& Logger::getInstance(){
    static Logger instance;
    return instance;
}

Logger::Logger(){
    log_file_.open("log.txt", std::ios::app); // 追加模式
    if(!log_file_.is_open()){
        std::cerr << "Failed to open log file!" << std::endl;
    }
}

Logger::~Logger(){
    if(log_file_.is_open()){
        log_file_.close();
    }
}

void Logger::log(const std::string& message){
    std::lock_guard<std::mutex> lock(log_mutex_);
    if(log_file_.is_open()){
        // 获取当前时间
        auto now = std::chrono::system_clock::now();
        std::time_t now_c = std::chrono::system_clock::to_time_t(now);
        log_file_ << std::ctime(&now_c) << ": " << message << std::endl;
    }
}

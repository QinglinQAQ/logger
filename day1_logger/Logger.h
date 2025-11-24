#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>

class Logger{
public:
    static Logger& getInstance();
    // 禁用拷贝构造和赋值操作符
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    void log(const std::string& message);
private:
    Logger();
    ~Logger();
    std::ofstream log_file_;
    std::mutex log_mutex_;
};
#endif // LOGGER_H